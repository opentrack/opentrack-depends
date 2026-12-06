/**
 * Copyright (c) 2025, Eyeware Tech SA.
 *
 * All rights reserved.
 *
 * @brief This sample demonstrates how to use the asynchronous data access method.
 *
 * The async listener delivers TrackingStateSet updates at the tracking rate. For consumers of
 * the sim game camera output (e.g. a game's render thread), call
 * @ref API::sample_smooth_sim_game_camera_state from the consumer's own loop instead — this
 * sample shows the two side by side, with the listener handling user/HUD updates and a
 * separate loop sampling the smoothed camera state at a higher cadence.
 *
 * @warning: the TrackingListener instance must be alive in between the
 * start_receiving_tracking_data_on_listener and the stop_receiving_tracking_data_on_listener calls.
 */
#include "../bet_sample_utils.h"
#include "eyeware/beam_eye_tracker.h"
#include <chrono>
#include <thread>

class MyTrackingListener : public eyeware::beam_eye_tracker::TrackingListener {

  public:
    MyTrackingListener(eyeware::beam_eye_tracker::TrackingDataReceptionStatus status)
        : m_previous_status(status) {
        print_tracking_data_reception_status(status);
    }

    void on_tracking_state_set_update(
        const eyeware::beam_eye_tracker::TrackingStateSet &tracking_state_set,
        const eyeware::beam_eye_tracker::Timestamp timestamp) override {

        print_latest_tracking_state_set(tracking_state_set, timestamp);
    }

    void on_tracking_data_reception_status_changed(
        eyeware::beam_eye_tracker::TrackingDataReceptionStatus status) override {

        print_tracking_data_reception_status_if_changed(m_previous_status, status);
        m_previous_status = status;
    }

  private:
    eyeware::beam_eye_tracker::TrackingDataReceptionStatus m_previous_status =
        eyeware::beam_eye_tracker::TrackingDataReceptionStatus::NOT_RECEIVING_TRACKING_DATA;
};

int main() {
    eyeware::beam_eye_tracker::API bet_api = create_bet_api_or_exit(
        "Async Sample", eyeware::beam_eye_tracker::ViewportGeometry{0, 0, 0, 0});

    // Create an instance of your custom listener, which is the class receiving updates.
    MyTrackingListener async_listener(bet_api.get_tracking_data_reception_status());

    // Start receiving tracking data.
    eyeware::beam_eye_tracker::TRACKING_LISTENER_HANDLE listener_handle =
        bet_api.start_receiving_tracking_data_on_listener(&async_listener);

    // Sampling loop running at ~60 Hz, independent of the listener callback frequency. This
    // mirrors what a game engine would do on its render thread.
    const auto end_time = std::chrono::steady_clock::now() + std::chrono::seconds(30);
    while (std::chrono::steady_clock::now() < end_time) {
        const eyeware::beam_eye_tracker::SimGameCameraState sim_game_camera_state_for_render_frame =
            bet_api.sample_smooth_sim_game_camera_state();
        print_sim_game_camera_state(bet_api, sim_game_camera_state_for_render_frame);
        std::this_thread::sleep_for(std::chrono::milliseconds(16));
    }

    bet_api.stop_receiving_tracking_data_on_listener(listener_handle);

    return 0;
}
