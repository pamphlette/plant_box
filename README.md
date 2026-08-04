This project maintains and track the microclimate in a plant growing bin for high-humidity loving tropicals. It consists of 3 components:

- **ESP32** with temp + humidity sensors and a small fan - this device measures takes data measurements at pre-defined intervals, sends them to a server over WiFi connected to a database and turns the onboard fan on/off based on a given humidity threshold. It iscapable of over-the-air firmware updates and posts a history of its recent logs to a local server page.
- **Raspberry Pi** running as a 24/7 server that exists to bridge the gap between the ESP & database. It accepts ESP measurements via an API, and stores them on a local file if the database is not accessible
- **Postgres server + Grafana dashboard** hosted on a PC - when the PC is on, the database accepts sensor backlog data, from here the Grafana dashboard can update.

**Grafana dashboard sample**:
<img width="1321" height="1189" alt="image" src="https://github.com/user-attachments/assets/5843d6db-eee6-49b9-8acf-03aafa420964" />


**ESP32 Log sample** (accessed using the ESP's IP address):
<img width="691" height="193" alt="image" src="https://github.com/user-attachments/assets/80242eb2-432d-4663-abb6-f895695a08d0" />
