# Raspberry pi server -- stays on 24/7 to listen for messages from the esp32.
# On recieving a new reading it checks to see if the postgres DB is active &
# posts the reading, otherwise it stores it in a json file until active again

from flask import Flask, request
from datetime import datetime
import buffer
import db_info
import json

# TODO: Thread lock shared between buffer file append & DB flush if adding more ESPs

app = Flask(__name__)           # make instance of Flask
                                # >flask run

@app.route('/api/log', methods=['POST'])
def log():
    # get data delivery, check that it has valid measurements and add datetime
    data = request.get_json()
    error = check_data(data)
    if error:
        return error
    data["date_time"] = datetime.now().replace(microsecond=0).isoformat()      # add current date + time

    handle_data(data)
    return "OK", 200
   

@app.route('/')
def hello():
    return 'the pi server is cooking'


def check_data(data):
    """Sanitize (check) that acquired data is valid"""
    temp = data.get("temp")
    hum = data.get("hum")

    if temp is None or hum is None:
        return "Bad Request: missing temp or hum", 400

    try:
        temp = float(temp)
        hum = float(hum)
    except (ValueError, TypeError):
        return "Bad Request: temp and hum must be numeric", 400
    
    print(f"received temp: {temp}")
    print(f"received hum: {hum}\n")


def handle_data(data):
    print("Attempting to post data:", json.dumps(data, indent=2))
    
    # if computer is online, push directly to DB
    if db_info.db_is_online():
        try:
            conn = db_info.db_connection()
            buffer.flush_to_db(conn)        # opportunistic flush if DB online
            db_info.add_data(conn, data)    # then append new data
            conn.close()
            print("Successfully flushed buffer and posted to DB")
        except Exception as e:
            print(f"DB error: {e}")
            buffer.add_to_file(data)        # fall back to buffer if DB call fails
    else:
        print("DB offline, buffering")
        buffer.add_to_file(data)            # park in DB if offline

if __name__ == "__main__":
    # For HTTPS: generate cert.pem and key.pem with openssl
    app.run(host="0.0.0.0", port=5001)