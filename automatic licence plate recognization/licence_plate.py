import numpy as np
import cv2
import imutils
import pytesseract
import os


pytesseract.pytesseract.tesseract_cmd = r"c:\Program Files (x86)\Tesseract-OCR\tesseract.exe"


cascade = cv2.CascadeClassifier("haarcascade_russian_plate_number.xml")


image = cv2.imread(r"C:\Users\Krrish\Downloads\car_image.jpg")
image = imutils.resize(image, width=500)


cv2.imshow("Original Image", image)
cv2.waitKey(0)


gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
cv2.imshow("1 - Grayscale Conversion", gray)
cv2.waitKey(0)


gray = cv2.bilateralFilter(gray, 11, 17, 17)
cv2.imshow("2 - Bilateral Filter", gray)
cv2.waitKey(0)


edged = cv2.Canny(gray, 170, 200)
cv2.imshow("3 - Canny Edges", edged)
cv2.waitKey(0)


cnts, hierarchy = cv2.findContours(edged.copy(), cv2.RETR_LIST, cv2.CHAIN_APPROX_SIMPLE)


img1 = image.copy()
cv2.drawContours(img1, cnts, -1, (0,255,0), 3)
cv2.imshow("4- All Contours", img1)
cv2.waitKey(0)


cnts = sorted(cnts, key=cv2.contourArea, reverse=True)[:30]
NumberPlateCnt = None  


idx = 7
for c in cnts:
    peri = cv2.arcLength(c, True)
    approx = cv2.approxPolyDP(c, 0.02 * peri, True)
    if len(approx) == 4:  
        NumberPlateCnt = approx
        x, y, w, h = cv2.boundingRect(c)
        new_img = gray[y:y + h, x:x + w]
        
        
        save_path = r'C:\Users\Krrish\Desktop\vs code\python\Cropped Images-Text'
        if not os.path.exists(save_path):
            os.makedirs(save_path)
        
        cv2.imwrite(os.path.join(save_path, f"{idx}.png"), new_img)
        idx += 1
        break


cv2.drawContours(image, [NumberPlateCnt], -1, (0, 255, 0), 3)
cv2.imshow("Final Image With Number Plate Detected", image)
cv2.waitKey(0)


Cropped_img_loc = os.path.join(save_path, f"{idx-1}.png")


cv2.imshow("Cropped Image", cv2.imread(Cropped_img_loc))


text = pytesseract.image_to_string(Cropped_img_loc, lang='eng')
print("Number Plate is:", text)

cv2.waitKey(0)
