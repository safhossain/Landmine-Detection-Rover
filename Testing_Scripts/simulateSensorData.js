const http = require('http');

const sessionId = new Date().toISOString();

const options = {
  hostname: 'raspberrypi.local',
  port: 3002,
  path: '/data',
  method: 'POST',
  headers: {
    'Content-Type': 'application/json'
  }
};

const INTERVAL_MS = 1000; // Send data every 1 second

// Helper functions to generate random numbers
function getRandomInt(min, max) {
  return Math.floor(Math.random() * (max - min + 1)) + min;
}

function getRandomFloat(min, max, decimals = 2) {
  return (Math.random() * (max - min) + min).toFixed(decimals);
}

// Get current time in HH:MM:SS format (UTC)
function getCurrentTimeString() {
  return new Date().toISOString().substr(11, 8);
}

// Generate sensor data array with 14 elements
function generateSensorData(sessionId) {
  // Use a unique timestamp string as the sessionId
  
  // Sensor readings (indices 1 to 13)
  const frontRightRpm = getRandomInt(1000, 3000);
  const frontLeftRpm  = getRandomInt(1000, 3000);
  const backRightRpm  = getRandomInt(1000, 3000);
  const backLeftRpm   = getRandomInt(1000, 3000);
  const averageRpm    = getRandomInt(1000, 3000);
  const robotSpeed    = parseFloat(getRandomFloat(0, 100, 2));
  const temperature   = parseFloat(getRandomFloat(-10, 40, 1));
  const pressure      = parseFloat(getRandomFloat(900, 1100, 1));
  const batteryVoltage = parseFloat(getRandomFloat(3, 6, 1));
  const timeValue     = getCurrentTimeString();
  const gpsLatitude   = getRandomFloat(-90, 90, 6);
  const gpsLongitude  = getRandomFloat(-180, 180, 6);
  const gpsAltitude   = parseFloat(getRandomFloat(0, 500, 1));

  // Array structure matches the server's expected format:
  // [session_id, front_right_wheel, front_left_wheel, back_right_wheel, back_left_wheel,
  //  average_rpm, robot_speed, temperature, pressure, battery_voltage, time,
  //  gps_latitude, gps_longitude, gps_altitude]
  return [
    sessionId,
    frontRightRpm,
    frontLeftRpm,
    backRightRpm,
    backLeftRpm,
    averageRpm,
    robotSpeed,
    temperature,
    pressure,
    batteryVoltage,
    timeValue,
    gpsLatitude,
    gpsLongitude,
    gpsAltitude
  ];
}

function sendSensorData() {
  const payload = JSON.stringify(generateSensorData(sessionId));

  const req = http.request(options, res => {
    let data = '';
    res.on('data', chunk => {
      data += chunk;
    });
    res.on('end', () => {
      console.log(`[HTTP] Response code: ${res.statusCode}, Server response: ${data}`);
    });
  });

  req.on('error', error => {
    console.error(`[HTTP] Error: ${error.message}`);
  });

  req.write(payload);
  req.end();
}

console.log(`Starting sensor data simulation. Sending data to ${options.hostname}:${options.port}${options.path} every ${INTERVAL_MS}ms.`);
setInterval(sendSensorData, INTERVAL_MS);
