import cv2 as cv
import numpy as np
import serial
import time


# ---------- SERIAL SETUP ----------
ser = serial.Serial("COM6", 9600)
time.sleep(2)
print("Serial connected")

# last_rgb = (-1, -1, -1)             # prevent spam
last_color = None
last_sent = None


cap = cv.VideoCapture(0)
cap.set(cv.CAP_PROP_FRAME_WIDTH, 1280)
cap.set(cv.CAP_PROP_FRAME_HEIGHT, 720)



while True:
    isTrue, frame = cap.read()
    if not isTrue:
        break

    hsv_frame = cv.cvtColor(frame, cv.COLOR_BGR2HSV)
    height, width, _, = frame.shape

    cx = int(width//2)
    cy = int(height//2)

    #pick pixel value
    pixel_center = hsv_frame[cy, cx]
    hue_value = pixel_center[0]
    h, s, v = hsv_frame[cy, cx]

    color = "undefined"

# ---------- NEUTRAL COLORS ----------
    if v < 50:
        color = "black"

    elif s < 30 and v > 200:
        color = "white"

    # elif s < 40:
    #     color = "gray"

    # ---------- COLORED (VALID HSV) ----------
    elif h < 7 or h >= 168:
        color = "red"

    elif h < 22:
        color = "orange"

    elif h < 33:
        color = "yellow"

    elif h < 78:
        color = "green"

    elif h < 95:
        color = "cyan"

    elif h < 120:
        color = "blue"

    elif h < 140:
        color = "purple"

    elif h < 167:
        color = "pink"

    # ---------- AVERAGE RGB OVER SMALL REGION ----------
    # 5×5 region centered at (cx, cy)
    roi = frame[cy-2:cy+3, cx-2:cx+3]

    b, g, r = roi.mean(axis=(0, 1)).astype(int)

    # safety clamp (prevents rare edge issues)
    b = int(np.clip(b, 0, 255))
    g = int(np.clip(g, 0, 255))
    r = int(np.clip(r, 0, 255))

    # ---------- SERIAL SEND ----------
    # if color != last_color and color != "undefined":
    #     ser.write((color + "\n").encode())
    #     last_color = color

    # Use the averaged ROI RGB (already computed earlier)
    msg = f"{color},{r},{g},{b},{h},{s},{v}"

    if msg != last_sent and color != "undefined":
        ser.write((msg + "\n").encode())
        last_sent = msg



    print(pixel_center)
    # pixel_center_bgr = frame[cy, cx]
    # b,g,r = int(pixel_center_bgr[0]), int(pixel_center_bgr[1]), int(pixel_center_bgr[2])
    # above lines use juts the center pixel

    cv.putText(frame, color, (10, 70), 0, 1.5, (b, g, r), 2)

    cv.circle(frame, (cx,cy), 5, (25,25,25), 3)

    cv.imshow("frame", frame)
    key = cv.waitKey(1)
    if key == ord('s'):
        break
    # if cv.waitKey(1) & 0xFF ==ord('s'):
    #     break

cap.release()
ser.close()  
cv.destroyAllWindows()