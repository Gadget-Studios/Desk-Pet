import os
import cv2
import numpy as np
import keyboard as key
import threading
import time
import arduino.app_utils as ard #Communication with MCU
def main():
    stop_event = threading.Event()
    key.on_press_key("c", lambda _: stop_event.set())

    img_centerx = 320
    img_centery = 240

    try:
        #2. Brighten the frame with gamma correction
        gamma = 1.5  # greater than 1.0 brightens; less than 1.0 darkens
        inv_gamma = 1.0 / gamma
        table = np.array(
            [((i / 255.0) ** inv_gamma) * 255 for i in range(256)],
            dtype=np.uint8,
        )

        # 4. Run YuNet face detection
        model_path = "face_detection_yunet_2023mar.onnx"
        if not os.path.exists(model_path):
            raise FileNotFoundError(
                f"Model not found at {model_path}. Download face_detection_yunet_2023mar.onnx into your Desk-Pet folder."
            )
        while not stop_event.is_set():
            #1. Initialize webcam (1 = external camera; use 0 for built-in)
            cam = cv2.VideoCapture(1)
            ret, frame = cam.read()
            cam.release()

            if not ret:
                print("Failed to capture image.")
                raise SystemExit(1)

            frame = cv2.LUT(frame, table)

            height, width = frame.shape[:2]
            detector = cv2.FaceDetectorYN.create(
                model=model_path,
                config="",
                input_size=(width, height),
                score_threshold=0.7,
                nms_threshold=0.3,
                top_k=5000,
            )

            _, faces = detector.detect(frame)

            recorded_faces = []
            if faces is not None:
                for face in faces:
                    x, y, w, h = map(int, face[:4])
                    cx = x + w // 2
                    cy = y + h // 2 
                    package = [x, y, w, h, cx, cy]
                    recorded_faces.append(package)
                    score = float(face[14])
                    cv2.rectangle(frame, (x, y), (x + w, y + h), (0, 255, 0), 2)
                    cv2.putText(
                        frame,
                        f"{score:.2f}",
                        (x, max(y - 8, 12)),
                        cv2.FONT_HERSHEY_SIMPLEX,
                        0.5,
                        (0, 255, 0),
                        1,
                    )

                min_dist = 999999
                ind = 0
                for recorded_face in recorded_faces: #Only keeps the face closest to the center
                    rcd_cx = recorded_face[4]
                    rcd_cy = recorded_face[5]

                    err_x = abs(img_centerx - rcd_cx)
                    err_y = abs(img_centery - rcd_cy)
                    tot_error = err_x + err_y
                    if tot_error < min_dist:
                        min_dist = tot_error
                        if ind != 0:
                            recorded_faces.pop(ind - 1)
                            ind = ind - 1
                    else:
                        recorded_faces.pop(ind)
                        ind = ind - 1
                    ind = ind + 1
                ard.Bridge.call("update_face_pos", x, y, w, h, cx, cy)
            else:
                print("No faces detected.")
            time.sleep(3)
    except Exception as e:
        print(e)
    finally:
        cam.release()
        key.unhook_all()
