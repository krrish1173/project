import numpy as np
import cv2
import imutils
import pytesseract
import pyttsx3
import os


pytesseract.pytesseract.tesseract_cmd = r"C:\Program Files (x86)\Tesseract-OCR\tesseract.exe"


def preprocess_image(image):
    image = cv2.imread(image)
    image = imutils.resize(image, width=800)
    
    cv2.imshow("Original Image", image)
    cv2.waitKey(0)

    gray = cv2.cvtColor(image, cv2.COLOR_BGR2GRAY)
    cv2.imshow("1 - Grayscale", gray)
    cv2.waitKey(0)

    gray = cv2.bilateralFilter(gray, 11, 17, 17)
    cv2.imshow("2 - Filtered", gray)
    cv2.waitKey(0)

    return gray, image


def extract_text_from_image(gray_image):
    text = pytesseract.image_to_string(gray_image, lang='eng')
    print("\n--- Extracted Text ---\n", text)
    return text


def speak(text):
    print("\n Speaking Text \n")
    engine = pyttsx3.init()
    engine.setProperty('rate', 150)  
    engine.say(text)
    engine.runAndWait()


if __name__ == "__main__":
    image = "C:/Users/image1.jpg" 

    if not os.path.exists(image):
        print(" Image not found. Please check the path.")
    else:
        gray_img, original_img = preprocess_image(image)
        text = extract_text_from_image(gray_img)
        speak(text)
        cv2.destroyAllWindows()
