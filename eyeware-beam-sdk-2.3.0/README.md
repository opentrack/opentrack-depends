# Beam Eye Tracker SDK

The Beam Eye Tracker SDK lets games and applications consume real-time head pose,
eye gaze, foveated rendering, immersive HUD, and in-game camera-control data from
the Beam Eye Tracker application.

## Package Contents

The release package is named `beam_eye_tracker_sdk-<version>` and contains:

- C and C++ APIs:
  - `include/eyeware/beam_eye_tracker.h`
  - `include/eyeware/beam_eye_tracker_c.h`
- Native client libraries:
  - Windows: `bin/win64/beam_eye_tracker_client.dll` and
    `lib/win64/beam_eye_tracker_client.lib`
  - Windows static runtime build: `bin/win64/beam_eye_tracker_client_MT.dll`
    and `lib/win64/beam_eye_tracker_client_MT.lib`
  - Linux: `lib/linux64/libbeam_eye_tracker_client.so`
  - macOS: `lib/macos/libbeam_eye_tracker_client.dylib`
- Python bindings for Python 3.8 through 3.14:
  - `python/package/eyeware`
  - `python/samples`
- Beta JavaScript/WebAssembly package:
  - `javascript/index.js`
  - `javascript/index.d.ts`
  - `javascript/lib`
  - `javascript/samples`
- C# wrapper:
  - `csharp/src/Eyeware/BeamEyeTracker.cs`
- C++ samples:
  - `cpp/samples`
- Windows game-engine packages:
  - `unity/beam-eye-tracker-plugin`
  - `godot/addons/beam_eye_tracker` (beta)
- Documentation, changelog, license, and third-party notices.

The default Windows library is built with `/MD` and therefore requires the
Microsoft Visual C++ Redistributable. The `_MT` Windows library is built with
the static runtime and does not require the redistributable. Prefer the default
`/MD` build unless your deployment constraints specifically require `/MT`.

## Requirements

- Beam Eye Tracker application installed and configured.
- A development environment for your target language or engine.
- CMake and a suitable C++ compiler if you build the C++ samples.
- Python users can install `beam-eye-tracker` with `pip` or add
  `python/package` from the SDK archive to `PYTHONPATH`.
- C# users must deploy the matching native Beam SDK client library for their
  desktop target platform next to their application or through the platform's
  normal loader path.
- JavaScript beta users need a browser or browser-based host that supports
  WebAssembly, Web Workers, and `SharedArrayBuffer`, or a Node.js runtime.

## C++ Samples

The `cpp/samples` folder contains:

- Polling, synchronous/wait-style, and asynchronous data-access samples.
- An auto-start sample that requests the Beam Eye Tracker application to launch
  and start tracking.
- A game-engine integration sample showing the recommended camera, HUD,
  viewport, and recentering patterns.

Use `build_samples.bat` on Windows or `build_samples.sh` on Linux/macOS. The
scripts create a local `bin` folder for the sample executables.

## Python Samples

Python samples mirror the C++ data-access and auto-start samples and are in
`python/samples`. They require a supported Python version.

## JavaScript Samples

The beta JavaScript package is in `javascript` and exposes an ES module API
backed by WebAssembly. It can be used from browsers, Electron renderer
processes, Electron main processes, and Node.js. It includes TypeScript
declarations, the generated wasm runtime files, and browser samples.

Browser hosts must serve the package with cross-origin isolation headers because
the wasm runtime uses pthreads and `SharedArrayBuffer`. From the `javascript`
directory, run:

```sh
python3 serve_samples.py
```

Then open `http://127.0.0.1:8765/samples/`.

For latency-critical desktop integrations, prefer the native C, C++, C#, or
Python SDK clients for the target platform.

## Documentation

Open `docs/index.html` from the package, or visit:

https://docs.beam.eyeware.tech/

## Copyright

Copyright (C) 2025 Eyeware Tech SA. All rights reserved.
