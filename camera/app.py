"""Raspberry Pi camera preview + local recording starter.
Run only on a Raspberry Pi with Picamera2 installed and a secured local network.
This service is independent of flight-control and does not control the aircraft.
"""
from pathlib import Path
from threading import Lock
from flask import Flask, Response, jsonify
from picamera2 import Picamera2
from picamera2.encoders import H264Encoder
from picamera2.outputs import FileOutput
from PIL import Image
import io

app = Flask(__name__)
camera = Picamera2()
camera.configure(camera.create_video_configuration(main={"size": (1280, 720), "format": "RGB888"}))
camera.start()
lock = Lock()
recording = False
output_dir = Path("recordings")
output_dir.mkdir(exist_ok=True)

def mjpeg_frames():
    while True:
        frame = camera.capture_array()
        buf = io.BytesIO()
        Image.fromarray(frame).save(buf, format="JPEG", quality=80)
        yield b"--frame\\r\\nContent-Type: image/jpeg\\r\\n\\r\\n" + buf.getvalue() + b"\\r\\n"

@app.get("/")
def index():
    return '<html><body><h2>Drone camera preview</h2><img src="/video" /></body></html>'

@app.get("/video")
def video():
    return Response(mjpeg_frames(), mimetype="multipart/x-mixed-replace; boundary=frame")

@app.post("/record/start")
def start_recording():
    global recording
    with lock:
        if recording:
            return jsonify(ok=False, message="Already recording"), 409
        path = output_dir / "flight.h264"
        encoder = H264Encoder(bitrate=8_000_000)
        camera.start_recording(encoder, FileOutput(str(path)))
        recording = True
    return jsonify(ok=True, file=str(path))

@app.post("/record/stop")
def stop_recording():
    global recording
    with lock:
        if not recording:
            return jsonify(ok=False, message="Not recording"), 409
        camera.stop_recording()
        recording = False
    return jsonify(ok=True)

if __name__ == "__main__":
    # Bind to localhost by default. Configure authenticated access before LAN exposure.
    app.run(host="127.0.0.1", port=8000, threaded=True)
