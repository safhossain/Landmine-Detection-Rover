require("dotenv").config();

const express = require('express');
const app = express();
const PORT = 3002;

app.use(express.json());

let counter = 0;
let errorCounter = 0;
let errorRate = 0;

/**
 * Processes sensor data by parsing and formatting it.
 * Instead of pushing to a database, it simply logs the processed data.
 *
 * @param {Array} request_from_robot - Sensor data array from the robot.
 */
function processSensorData(request_from_robot) {
  try {
    // Ensure proper GPS formatting (remove N, S, E, W)
    let gps_latitude = parseFloat(request_from_robot[11].replace(/[^\d.-]/g, ""));
    let gps_longitude = parseFloat(request_from_robot[12].replace(/[^\d.-]/g, ""));

    // Ensure time is stored as a valid Date object
    let parsedTime = new Date(`2025-03-28T${request_from_robot[10]}Z`);

    let processedData = {
      "front_right_wheel": parseFloat(request_from_robot[1]),
      "front_left_wheel": parseFloat(request_from_robot[2]),
      "back_right_wheel": parseFloat(request_from_robot[3]),
      "back_left_wheel": parseFloat(request_from_robot[4]),
      "average_rpm": parseFloat(request_from_robot[5]),
      "robot_speed": parseFloat(request_from_robot[6]),
      "temperature": parseFloat(request_from_robot[7]),
      "pressure": parseFloat(request_from_robot[8]),
      "battery_voltage": parseFloat(request_from_robot[9]),
      "time": parsedTime,  // Corrected time format
      "gps_latitude": gps_latitude,  // Fixed GPS formatting
      "gps_longitude": gps_longitude,
      "gps_altitude": parseFloat(request_from_robot[13])
    };

    console.log("Processed sensor data:", processedData);
  } catch (error) {
    console.log("Error processing JSON:", error);
  }
}

// Endpoint receives POST requests at /data
app.post('/data', async (req, res) => {
  console.log('Received data:', req.body);
  updateCountStats(0);
  printCountStats();
  processSensorData(req.body);
  res.status(200).send('OK');
});

// Error handling middleware for malformed JSON
app.use((err, req, res, next) => {
  updateCountStats(1);
  if (err instanceof SyntaxError && 'body' in err) {
    console.error('Bad JSON:', err.message);
    printCountStats();
    return res.status(400).send({ error: 'Invalid JSON' });
  }
  printCountStats();
  res.status(500).send({ error: 'Something went wrong' });
});

app.get('/', (req, res) => {
  res.send('Server is running. Send a POST to /data to see results.');
});

app.listen(PORT, () => {
  console.log(`Server listening on port ${PORT}`);
});

function updateCountStats(x) {
  switch (x) {
    case 0:
      counter++;
      break;
    case 1:
      counter++;
      errorCounter++;
      break;
    default:
      break;
  }
}

function printCountStats() {
  console.log(`Success Count:\t${counter}`);
  console.log(`Error Count:\t${errorCounter}`);
  if (counter > 0 || errorCounter > 0) {
    errorRate = 100 * errorCounter / (errorCounter + counter);
  }
  console.log(`Error Rate:\t${errorRate.toFixed(2)}%`);
}
