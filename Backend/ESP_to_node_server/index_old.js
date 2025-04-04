require("dotenv").config();

const express = require('express');
const app = express();
const PORT = 3002;

app.use(express.json());

const mongoose = require("mongoose");

const mongo_db_api = process.env.MONGO_DB_API;
mongoose.connect(mongo_db_api, { useNewUrlParser: true, useUnifiedTopology: true })
  .then(() => console.log("Connected to MongoDB"))
  .catch(err => console.error("MongoDB connection error:", err));

const session_data  = require('./robot_database_schema');
const mine_data     = require('./mine_found_schema');

const robot_model = mongoose.model('robot', session_data);
const mine_model = mongoose.model('mine', mine_data);

let counter = 0;
let errorCounter = 0;
let errorRate = 0;

async function parse_and_send_json_to_database(request_from_robot) {
  try {
    // Ensure proper GPS formatting (remove any non-numeric characters except - and .)
    let gps_latitude = parseFloat(request_from_robot[11].replace(/[^\d.-]/g, ""));
    let gps_longitude = parseFloat(request_from_robot[12].replace(/[^\d.-]/g, ""));

    // Ensure time is stored as a valid Date object.
    let parsedTime = new Date(`2025-03-28T${request_from_robot[10]}Z`);

    // Build an object containing the new sensor reading values
    let sensorData = {
      front_right_wheel: parseFloat(request_from_robot[1]),
      front_left_wheel: parseFloat(request_from_robot[2]),
      back_right_wheel: parseFloat(request_from_robot[3]),
      back_left_wheel: parseFloat(request_from_robot[4]),
      average_rpm: parseFloat(request_from_robot[5]),
      robot_speed: parseFloat(request_from_robot[6]),
      temperature: parseFloat(request_from_robot[7]),
      pressure: parseFloat(request_from_robot[8]),
      battery_voltage: parseFloat(request_from_robot[9]),
      time: parsedTime,  // Corrected time format
      gps_latitude: gps_latitude.toString(),  // Save as string per schema
      gps_longitude: gps_longitude.toString(),
      gps_altitude: parseFloat(request_from_robot[13])
    };

    // Update the document for this session by pushing each new value into the corresponding array
    await robot_model.findOneAndUpdate(
      { session_id: request_from_robot[0] }, // find document by session id
      { $push: {
          front_right_wheel: sensorData.front_right_wheel,
          front_left_wheel: sensorData.front_left_wheel,
          back_right_wheel: sensorData.back_right_wheel,
          back_left_wheel: sensorData.back_left_wheel,
          average_rpm: sensorData.average_rpm,
          robot_speed: sensorData.robot_speed,
          temperature: sensorData.temperature,
          pressure: sensorData.pressure,
          battery_voltage: sensorData.battery_voltage,
          time: sensorData.time,
          gps_latitude: sensorData.gps_latitude,
          gps_longitude: sensorData.gps_longitude,
          gps_altitude: sensorData.gps_altitude
        }
      },
      { upsert: true, new: true, setDefaultsOnInsert: true }
    );
  } catch (error) {
    console.log("Error processing JSON:", error);
  }
}

// This endpoint receives POST requests at /data
app.post('/data', async (req, res) => {
  console.log('Received data:', req.body);
  updateCountStats(0);
  printCountStats();
  await parse_and_send_json_to_database(req.body);
  res.status(200).send('OK');
});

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
  if ((counter > 0) || (errorCounter > 0)) {
    errorRate = 100 * errorCounter / (errorCounter + counter);
  }
  console.log(`Error Rate:\t${errorRate.toFixed(2)}%`);
}
