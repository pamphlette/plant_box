import os
import json
import db_info

# expect each row to be 60-80 bytes depending on values
# {"date_time": "2025-12-15T05:55:55", "temp": 44.44, "hum": 12.12}

# buffer file path always resolves to the same location as this script
BASE_DIR = os.path.dirname(os.path.abspath(__file__))
BUFFER_FILE = os.path.join(BASE_DIR, "buffer.jsonl")

def flush_to_db(conn):
    """Moves all rows in buffer file to DB and clears it.
    Assumes DB connection is valid, does nothing if buffer is empty"""
    rows = read_buffer_file()                   # return if nothing to upload
    if not rows:
        return
    
    db_info.bulk_insert_data(conn, rows)        # insert into db
    clear_buffer_file()


def add_to_file(entry):
    """Append a single sensor reading (dict) to the buffer as a JSON line."""
    with open(BUFFER_FILE, 'a') as file:
        file.write(json.dumps(entry) + '\n')
    print("Added data to buffer file")


def read_buffer_file():
    """Return all existing entries in buffer file as a list of python objects"""
    if not os.path.exists(BUFFER_FILE):
        return []
    with open(BUFFER_FILE, 'r') as file:
        rows = file.read().splitlines()
    return [json.loads(row) for row in rows if row.strip()]


def clear_buffer_file():
    """Wipe the buffer file."""
    with open(BUFFER_FILE, "w") as f:
        pass