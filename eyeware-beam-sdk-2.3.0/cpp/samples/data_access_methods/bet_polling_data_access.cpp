/**
 * Copyright (c) 2025, Eyeware Tech SA.
 *
 * All rights reserved.
 *
 * @brief This sample demonstrates how to use the polling data access method.
 *
 * The polling pattern is well suited for loops already driven by an external event (for example,
 * a game's frame loop). Note that for an in-game camera consumer, the recommended pattern is to
 * query @ref API::sample_smooth_sim_game_camera_state on each iteration of the consumer's loop,
 * independently of whether a new TrackingStateSet has arrived. This sample interleaves both:
 * polling TrackingStateSet for user state, HUD and foveated rendering data, and sampling the
 * smoothed sim camera state on every iteration.
 */
#include "../bet_sample_utils.h"
#include "eyeware/beam_eye_tracker.h"
#include <chrono>
#include <memory>
#include <thread>

int main() {

    eyeware::beam_eye_tracker::API bet_api =
        create_bet_api_or_exit("Polling Sample", eyeware::beam_eye_tracker::ViewportGeometry());

    // We hold a timestamp instance useful to sync the data reception.
    eyeware::beam_eye_tracker::Timestamp last_update_timestamp_sec{
        eyeware::beam_eye_tracker::NULL_DATA_TIMESTAMP};

    std::unique_ptr<eyeware::beam_eye_tracker::TrackingStateSet> last_received_tracking_state_set;

    eyeware::beam_eye_tracker::TrackingDataReceptionStatus previous_status =
        bet_api.get_tracking_data_reception_status();

    print_tracking_data_reception_status(previous_status);

    int count = 0;
    // Access 1 minute of data (assuming a 10fps events)
    while (count < 10 * 60) {

        // Follow up with the status of the tracking data reception.
        eyeware::beam_eye_tracker::TrackingDataReceptionStatus status =
            bet_api.get_tracking_data_reception_status();
        print_tracking_data_reception_status_if_changed(previous_status, status);
        previous_status = status;

        // Polling for new data follows the synchronous data access method, but with a timeout of
        // 0ms. This means that the function will return immediately.
        // Similarly, last_update_timestamp_sec is updated in case of new data.
        if (bet_api.wait_for_new_tracking_state_set(last_update_timestamp_sec, 0)) {
            // This is how we access the latest TrackingStateSet.
            // It is only movable, thus this is a way to retain it.
            last_received_tracking_state_set =
                std::make_unique<eyeware::beam_eye_tracker::TrackingStateSet>(
                    std::move(bet_api.get_latest_tracking_state_set()));

            print_latest_tracking_state_set(*last_received_tracking_state_set,
                                            last_update_timestamp_sec);

            count++;
        }

        // Sample the smoothed sim game camera state on every loop iteration, regardless of
        // whether a new TrackingStateSet has arrived. This is the recommended access pattern
        // for an in-game camera consumer.
        const eyeware::beam_eye_tracker::SimGameCameraState sim_game_camera_state_for_render_frame =
            bet_api.sample_smooth_sim_game_camera_state();
        print_sim_game_camera_state(bet_api, sim_game_camera_state_for_render_frame);

        // To simulate an "external event" driving this thread at 10fps, we sleep 100ms to simulate
        // a thread loop driven by other events.
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }

    return 0;
}
