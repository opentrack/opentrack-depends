/**
 * Copyright (c) 2025, Eyeware Tech SA.
 *
 * All rights reserved.
 *
 * @brief This sample demonstrates how to use the synchronous data access method.
 *
 * Note on the in-game camera signal: if your end goal is to feed an in-game camera from the
 * smoothed sim camera output, prefer @ref API::sample_smooth_sim_game_camera_state called from
 * your render loop over reading TrackingStateSet::sim_game_camera_state(). The former is
 * smoothed at the rate the consumer queries; the latter is a snapshot at the tracking rate.
 * The TrackingStateSet path remains valid for other data (user state, HUD signals, foveated
 * rendering) and is illustrated here for completeness. See the game_engine_integration sample
 * for the recommended pattern.
 */
#include "../bet_sample_utils.h"
#include "eyeware/beam_eye_tracker.h"
#include <memory>

int main() {
    eyeware::beam_eye_tracker::API bet_api =
        create_bet_api_or_exit("Sync Sample", eyeware::beam_eye_tracker::ViewportGeometry());

    // We hold a timestamp instance useful to sync the data reception.
    eyeware::beam_eye_tracker::Timestamp last_update_timestamp_sec{
        eyeware::beam_eye_tracker::NULL_DATA_TIMESTAMP};

    std::unique_ptr<eyeware::beam_eye_tracker::TrackingStateSet> last_received_tracking_state_set;

    eyeware::beam_eye_tracker::TrackingDataReceptionStatus previous_status =
        bet_api.get_tracking_data_reception_status();

    print_tracking_data_reception_status(previous_status);

    int count = 0;
    // Access 1 minute of data (assuming a 30fps webcam)
    while (count < 30 * 60) {
        const unsigned int wait_timeout_ms = 1000;

        // Follow up with the status of the tracking data reception.
        eyeware::beam_eye_tracker::TrackingDataReceptionStatus status =
            bet_api.get_tracking_data_reception_status();
        print_tracking_data_reception_status_if_changed(previous_status, status);
        previous_status = status;

        // Wait for a new frame. If this function returns true, then there is a new frame and
        // last_update_timestamp_sec is updated.
        if (bet_api.wait_for_new_tracking_state_set(last_update_timestamp_sec, wait_timeout_ms)) {
            // This is how we access the latest TrackingStateSet.
            // It is only movable, thus this is a way to retain it.
            last_received_tracking_state_set =
                std::make_unique<eyeware::beam_eye_tracker::TrackingStateSet>(
                    std::move(bet_api.get_latest_tracking_state_set()));

            print_latest_tracking_state_set(*last_received_tracking_state_set,
                                            last_update_timestamp_sec);

            // The SimGameCameraState held by the TrackingStateSet is a snapshot at the tracking
            // rate. For an in-game camera consumer it is preferable to query
            // bet_api.sample_smooth_sim_game_camera_state() from the render loop instead. See
            // the game_engine_integration sample for the recommended pattern.
            print_sim_game_camera_state(bet_api,
                                        last_received_tracking_state_set->sim_game_camera_state());

            count++;
        }
    }

    return 0;
}
