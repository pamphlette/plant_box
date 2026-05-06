from flask import Flask, request
from datetime import datetime
import buffer
import db_info

# TODO: Thread lock shared between buffer file append & DB flush if adding more ESPs

app = Flask(__name__)           # make instance of Flask
                                # >flask run

@app.route('/api/log', methods=['POST'])
def log():
    data = request.get_json()
    error = check_data(data)
    if error:
        return error
    data["date_time"] = datetime.now().isoformat()      # add current date + time

    handle_data(data)
    return "OK", 200
   
@app.route('/')
def hello():
    return 'the pi is cooking'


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
    
    print(f"temp: {temp}")
    print(f"hum: {hum}")


def handle_data(data):
    # if computer is online, push directly to DB
    if db_info.db_is_online():
        conn = db_info.db_connection()
        buffer.flush_to_db(conn)                # do an opportunistic flush if DB online
        db_info.add_data(conn, data)            # then append new data to it
        conn.close()
        print("Flushed buffer data to DB")
    else:
        buffer.add_to_file(data)                # park it in buffer if computer offline

if __name__ == "__main__":
    # For HTTPS: generate cert.pem and key.pem with openssl
    app.run(host="0.0.0.0", port=5000)