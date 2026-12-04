#!/bin/bash

DIR="$HOME/Downloads/starter/lab6"
cd "$DIR" || exit 1

# Stop any process currently listening on TCP port 1883.
PIDS=$(sudo ss -ltnp 'sport = :1883' |
  grep -oP 'pid=\K[0-9]+' |
  sort -u)

if [[ -n "$PIDS" ]]; then
  while IFS= read -r pid; do
    echo "Stopping process $pid listening on port 1883"
    sudo kill -TERM "$pid"
  done <<< "$PIDS"
fi

IP=$(grep -oP '#define\s+MQTT_BROKER_IP\s+"\K[^"]+' firmware/src/config.hpp)

konsole --new-tab -p tabtitle=BROKER -e bash -c "cd '$DIR'; mosquitto -c mosquitto.conf -v; exec bash" &

sleep 2

konsole --new-tab -p tabtitle=SUB -e bash -c "cd '$DIR'; mosquitto_sub -h '$IP' -p 1883 -t 'iot/#' -F '%I %t [q%q r%r] %p'; exec bash" &

konsole --new-tab -p tabtitle=EXPRESS -e bash -c "cd '$DIR/server'; npm install; npm run dev; exec bash" &

konsole --new-tab -p tabtitle=UART -e bash -c "cd '$DIR'; while [ ! -e /dev/ttyACM0 ]; do sleep 1; done; stty -F /dev/ttyACM0 115200 raw -echo; cat /dev/ttyACM0 | ts '%H:%M:%.S'; exec bash" &

konsole --new-tab -p tabtitle=WORK -e bash -c "cd '$DIR'; exec bash" &
