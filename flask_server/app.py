from flask import Flask, request, jsonify, render_template
from flask_socketio import SocketIO, emit
from flask_cors import CORS
from datetime import datetime
import threading
import time

app = Flask(__name__)
CORS(app)
socketio = SocketIO(app, cors_allowed_origins="*")

system_state = {
    'auto_mode': True,
    'led': False,
    'buzzer': False,
    'current_temp': 0,
    'current_hum': 0,
    'current_light': 0,
    'threshold_temp': 34.5,
    'threshold_light': 3500
}


@app.route('/api/data', methods=['POST'])
def receive_data():
    data = request.json
    system_state['current_temp'] = data.get('temperature', 0.0)
    system_state['current_hum'] = data.get('humidity', 0.0)
    system_state['current_light'] = data.get('light', 0.0)

    if system_state['auto_mode']:
        system_state['led'] = system_state['current_light'] > system_state['threshold_light']
        system_state['buzzer'] = system_state['current_temp'] > system_state['threshold_temp']
    
    
    socketio.emit('sensor_update', {
        'temp': system_state['current_temp'],
        'hum': system_state['current_hum'],
        'light': system_state['current_light'],
        'led': system_state['led'],
        'buzzer': system_state['buzzer']
    })
    
    return jsonify({
        "status": "success", 
        "auto_mode": system_state['auto_mode'],
        "threshold_temp": system_state['threshold_temp'],
        "threshold_light": system_state['threshold_light'],
        "led": system_state['led'], 
        "buzzer": system_state['buzzer']})

@app.route('/api/commands', methods=['GET'])
def get_commands():
    return jsonify({
        'led': system_state['led'],
        'buzzer': system_state['buzzer'],
        'auto_mode': system_state['auto_mode']
    })

@app.route('/api/thresholds', methods=['POST'])
def set_thresholds():
    data = request.json
    system_state['threshold_temp'] = float(data.get('temp_threshold', 34.5))
    system_state['threshold_light'] = float(data.get('light_threshold', 3500))
    return jsonify({"status": "success"})

@app.route('/api/mode', methods=['POST'])
def set_mode():
    data = request.json

    if 'auto_mode' in data:
        system_state['auto_mode'] = bool(data['auto_mode'])

    if not system_state['auto_mode']:
        if 'led' in data:
            system_state['led'] = bool(data['led'])
        if 'buzzer' in data:
            system_state['buzzer'] = bool(data['buzzer'])

    return jsonify({
        "auto_mode": system_state['auto_mode'],
        "led": system_state['led'],
        "buzzer": system_state['buzzer']
    })

@app.route('/api/force', methods=['POST'])
def force_control():
    data = request.json
    system_state['auto_mode'] = False

    if 'led' in data:
        system_state['led'] = bool(data['led'])
    if 'buzzer' in data:
        system_state['buzzer'] = bool(data['buzzer'])

    return jsonify({
        "status": "success",
        "auto_mode": system_state['auto_mode'],
        "led": system_state['led'],
        "buzzer": system_state['buzzer']
    })

@app.route('/')
def index():
    return render_template('dashboard.html')

if __name__ == '__main__':
    socketio.run(app, host='0.0.0.0', port=5000, debug=True)