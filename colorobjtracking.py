import cv2 as cv
from color_recog.util import get_mask
from PIL import Image


COLORS = {
    "red":     [0,   0, 255],
    "orange":  [0,  60, 255],
    "yellow":  [0, 255, 255],
    "green":   [0, 255,   0],
    "cyan":    [160, 160,  0],
    "blue":    [255,  0,   0],
    "purple":  [255,  0, 120],
    "pink":    [120,  0, 255],
    "white":   [255, 255, 255],
    "black":   [0,   0,   0]
}

color_name = "yellow"          # ← change color here
color = COLORS[color_name]

cap = cv.VideoCapture(0)
while True:
    ret, frame = cap.read()

    hsvImg = cv.cvtColor(frame, cv.COLOR_BGR2HSV)
    # lower_lim, upper_lim =  get_limits(color=color)

    # mask = cv.inRange(hsvImg, lower_lim, upper_lim)
    mask = get_mask(hsvImg, color, hue_width=12)

    mask_ = Image.fromarray(mask)
    bbox = mask_.getbbox()

    # print(bbox)
    if bbox is not None:
        x1, y1, x2, y2 = bbox
        cv.rectangle(frame, (x1, y1), (x2, y2), (0,255,0), 5)
    
    cv.imshow('frame', frame)

    if cv.waitKey(1) & 0xFF ==ord('q'):
        break

cap.release()
cv.destroyAllWindows()