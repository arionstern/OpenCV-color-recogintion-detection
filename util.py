import numpy as np
import cv2 as cv

# def get_limits(color):
#     c= np.uint8([[color]]) #here insert the bgr vals you wish to convert
#     hsvC = cv.cvtColor(c, cv.COLOR_BGR2HSV)

#     lowerLimit = hsvC[0][0][0] - 10, 100, 100
#     upperLimit = hsvC[0][0][0] + 10, 255, 255

#     lowerLimit = np.array(lowerLimit, dtype=np.uint8)
#     upperLimit = np.array(upperLimit, dtype=np.uint8)

#     return lowerLimit, upperLimit

def get_mask(hsv_img, color, hue_width=10, s_min=100, v_min=100):
    c = np.uint8([[color]])
    hsvC = cv.cvtColor(c, cv.COLOR_BGR2HSV)
    h = int(hsvC[0][0][0])

    # ---------- NORMAL CASE ----------
    if hue_width <= h <= 179 - hue_width:
        lower = np.array([h - hue_width, s_min, v_min])
        upper = np.array([h + hue_width, 255, 255])
        return cv.inRange(hsv_img, lower, upper)

    # ---------- WRAP-AROUND (RED) ----------
    lower1 = np.array([0, s_min, v_min])
    upper1 = np.array([h + hue_width, 255, 255])

    lower2 = np.array([179 - (hue_width - h), s_min, v_min])
    upper2 = np.array([179, 255, 255])

    mask1 = cv.inRange(hsv_img, lower1, upper1)
    mask2 = cv.inRange(hsv_img, lower2, upper2)

    return cv.bitwise_or(mask1, mask2)

