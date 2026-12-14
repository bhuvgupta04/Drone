# Camera subsystem

The starter app provides an MJPEG preview endpoint and local H.264 recording endpoints for Raspberry Pi + Picamera2.

## Setup
- Use Raspberry Pi OS and enable the supported camera stack.
- Install Picamera2 using the OS package manager.
- Create a virtual environment compatible with the system Picamera2 package; install Flask from `requirements.txt`.
- Run `python app.py`; open `http://127.0.0.1:8000` on the Pi.

## Important
- This is a bench prototype, not a secure production video link.
- The server binds to localhost. Do not expose it to the internet or an untrusted Wi-Fi network.
- Add authentication, encryption, storage rotation, disk-space checks and reliable shutdown handling before use.
- Verify camera module, encoder API and recording path on the exact Raspberry Pi OS/Picamera2 version. The video path and recording API may need adaptation.
- This software is independent of the flight controller. It does not provide telemetry, control or guaranteed range.
