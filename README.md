# VisionTrack

A C++17/OpenCV desktop demo for real-time motion-region detection from a webcam or recorded video. Frames are converted to grayscale, smoothed, differenced, thresholded and grouped into contours. Bounding boxes and processing latency are displayed live. No frames are uploaded or saved.

## Build on macOS

```sh
brew install cmake opencv
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
ctest --test-dir build --output-on-failure
./build/visiontrack
```

Grant camera permission to your terminal if prompted. Press q or Escape to exit. For a local video use `./build/visiontrack /path/to/video.mp4`.

## Design and limitations

`MotionDetector` maintains the previous grayscale frame; the CLI handles capture and rendering. Synthetic tests cover static frames, motion and stationary objects. CI builds and runs tests on Linux without a camera. Frame differencing detects changes, not semantic objects or persistent identities; camera movement and lighting changes can cause false positives. The latency overlay measures detection and box drawing, not end-to-end camera latency. This is a local demo, not a production tracking system.
