import asyncio
from io import BytesIO
from fastapi import FastAPI, WebSocket
from fastapi.responses import StreamingResponse
from PIL import Image, UnidentifiedImageError
import uvicorn

app = FastAPI()
image_data = None

# MJPEG stream route
@app.get("/normal_stream")
async def index():
    async def image_stream():
        global image_data
        while True:
            if image_data:
                try:
                    image = Image.open(BytesIO(image_data))
                    buf = BytesIO()
                    image.save(buf, format="JPEG")
                    frame = buf.getvalue()
                    yield (
                        b"--frame\r\n"
                        b"Content-Type: image/jpeg\r\n\r\n" + frame + b"\r\n"
                    )
                    await asyncio.sleep(0.05)  # 20 fps
                except Exception:
                    continue
            else:
                await asyncio.sleep(0.1)
    return StreamingResponse(image_stream(), media_type="multipart/x-mixed-replace; boundary=frame")

# WebSocket endpoint to receive images
@app.websocket("/")
async def websocket_endpoint(websocket: WebSocket):
    global image_data
    await websocket.accept()
    try:
        while True:
            data = await websocket.receive()
            data = data.get('bytes')
            if data and is_valid_image(data):
                image_data = data
    except Exception as e:
        pass

def is_valid_image(image_bytes):
    if len(image_bytes) > 5000:
        try:
            Image.open(BytesIO(image_bytes))
            return True
        except UnidentifiedImageError:
            print("Invalid image")
    return False

# Run everything with uvicorn
if __name__ == "__main__":
    uvicorn.run(app, host="0.0.0.0", port=3001)
