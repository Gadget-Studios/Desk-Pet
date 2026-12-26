from flask import Flask, request, jsonify
import arduino.app_utils as ard #Communication with MCU
app = Flask(__name__)

@app.route("/", methods=["GET"])
def home(): #Quick browser check
    return "Desk-Pet receiver running", 200

@app.route("/face", methods=["POST"])
def face():
    data = request.get_json(silent=True)
    if not isinstance(data, dict):
        return jsonify({"error": "Invalid JSON"}), 400

    try:
        x = int(data["x"])
        y = int(data["y"])
        w = int(data["w"])
        h = int(data["h"])
        cx = int(data["cx"])
        cy = int(data["cy"])
    except Exception as e:
        print(e)
        return jsonify({"error": "Expected integer x, y, w, h, cx, cy"}), 400

    ard.Bridge.call("update_face_pos", x, y, w, h, cx, cy)
    print("Received:", data)
    return jsonify({"status": "ok"}), 200
def main():
    app.run(host="0.0.0.0", port=5001, debug=False, use_reloader=False, threaded=False) #Keeps Bridge calls from overlapping

main()