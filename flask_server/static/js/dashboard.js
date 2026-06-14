const socket = io();

const tempElement = document.getElementById('temp');
const lightElement = document.getElementById('light');
const humElement = document.getElementById('hum');
const tempStatus = document.getElementById('temp_status');
const lightStatus = document.getElementById('light_status');
const humStatus = document.getElementById('hum_status');
const autoModeCheckbox = document.getElementById('auto_mode');
const tempThresholdInput = document.getElementById('temp_threshold');
const lightThresholdInput = document.getElementById('light_threshold');
const saveThresholdsBtn = document.getElementById('saveThresholds');

let ledState = false;
let buzzerState = false;

socket.on('sensor_update', (data) => {
    tempElement.innerHTML = parseFloat(data.temp).toFixed(1) + '°C';
    lightElement.innerHTML = data.light;
    humElement.innerHTML = parseFloat(data.hum).toFixed(1) + '%';

    tempStatus.innerHTML = data.temp > 34.5 ? '⚠️ High Temperature' : '✅ Normal temperature';
    tempStatus.className = data.temp > 34.5 ? 'warning' : 'normal';

    lightStatus.innerHTML = data.light > 3500 ? '🌙 Dim Light' : '☀️ Sufficient Light';

    if (data.hum > 70) {
        humStatus.innerHTML = '💧 High Humidity';
        humStatus.className = 'warning';
    } else if (data.hum < 30) {
        humStatus.innerHTML = '🌵 Low Humidity';
        humStatus.className = 'warning';
    } else {
        humStatus.innerHTML = '✅ Normal Humidity';
        humStatus.className = 'normal';
    }

    ledState = data.led;
    buzzerState = data.buzzer;
});

autoModeCheckbox.addEventListener('change', () => {
    fetch('/api/mode', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({
            auto_mode: autoModeCheckbox.checked
        })
    });
});

document.getElementById('led_btn').addEventListener('click', () => {
    ledState = !ledState;
    autoModeCheckbox.checked = false;
    fetch('/api/force', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({led: ledState})
    });
});

document.getElementById('buzzer_btn').addEventListener('click', () => {
    buzzerState = !buzzerState;
    autoModeCheckbox.checked = false;
    fetch('/api/force', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({buzzer: buzzerState})
    });
});

saveThresholdsBtn.addEventListener('click', () => {
    fetch('/api/thresholds', {
        method: 'POST',
        headers: {'Content-Type': 'application/json'},
        body: JSON.stringify({
            temp_threshold: parseFloat(tempThresholdInput.value),
            light_threshold: parseFloat(lightThresholdInput.value)
        })
    });
});
