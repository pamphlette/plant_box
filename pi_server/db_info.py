import psycopg2
import db_login
import socket

# TODO: def delete_data when needed

def db_is_online(timeout=3):
    """Checks if Postgres host is available on the given port

    returns: 
        bool: True if reachable, False otherwise"""
    try:
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(timeout)
        result = sock.connect_ex((db_login.DB_HOST, int(db_login.DB_PORT)))
        sock.close()
        if result == 0:
            print("Database is online")
            return True
        else:
            print(f"Database is NOT online - error code: {result}")
            return False
    except socket.error as e:
        print(f"DB Socket error: {e}")
        return False
        

def db_connection():
    """Attempts to connect to the Postgre database given the provided 
     credentials in the db_login file

    returns:
        connection: Connection to PG database or None if unsucessful
    """    
    try:
        connection = psycopg2.connect(database = db_login.DB_NAME,
                                user = db_login.DB_USER,
                                password = db_login.DB_PASSWORD,
                                host = db_login.DB_HOST,
                                port = db_login.DB_PORT)
        print("Database connected successfully")
        return connection
    
    except psycopg2.OperationalError as e: 
        print("Database not connected successfully")
        print(e)
        return None

# add data to pbox table
def add_data(conn, data):
    """Inserts a json object (data row) into given db connection \n
    Assumes json object has keys: date_time, temp, hum"""
    cur = conn.cursor()

    date_time = data.get("date_time")
    temp = data.get("temp")
    hum = data.get("hum")

    cur.execute("""
        INSERT INTO sensor_data (read, temp, hum) VALUES
	    (%s, %s, %s);""", (date_time, temp, hum))

    print("Successfully posted data to DB")
    cur.close()
    conn.commit()

def bulk_insert_data(conn, data):
    """Inserts a list of python objects (data rows) into given db connection\n
    Assumes json objects have keys: date_time, temp, hum"""
    cur = conn.cursor()
    rows = [(sample.get("date_time"), sample.get("temp"), sample.get("hum")) for sample in data]

    cur.executemany("""
        INSERT INTO sensor_data (read, temp, hum) VALUES (%s,%s,%s)            
        """, rows)

    conn.commit()
    cur.close()
    print(f"{len(rows)} rows from buffer file inserted into DB \"sensor_data\"")

# read all values from data
def read_data(conn):
    cur = conn.cursor()
    try:
        cur.execute("SELECT * FROM sensor_data;")
        for row in cur.fetchall():
            print(row)
    finally:
        cur.close()

