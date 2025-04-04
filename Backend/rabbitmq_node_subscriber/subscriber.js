require("dotenv").config();
const amqp = require("amqplib");
const mongoose = require("mongoose");

const RABBITMQ_URL = "amqp://localhost";
const QUEUE_NAME = "sensor_data";
const mongo_db_api = process.env.MONGO_DB_API;

mongoose.connect(mongo_db_api, { useNewUrlParser: true, useUnifiedTopology: true })
  .then(() => console.log("Connected to MongoDB"))
  .catch(err => console.error("MongoDB connection error:", err));

const session_data  = require('./robot_database_schema');
const mine_data     = require('./mine_found_schema');
const robot_model = mongoose.model('robot', session_data);

async function parse_and_send_json_to_database(request_from_robot) {
  try {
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
      time: request_from_robot[10], // Corrected time format
      gps_latitude: request_from_robot[11].toString(), // Save as string per schema
      gps_longitude: request_from_robot[11].toString(),
      gps_altitude: parseFloat(request_from_robot[13]),
    };

    // Update the document for this session by pushing each new value into the corresponding array
    await robot_model.findOneAndUpdate(
      { session_id: request_from_robot[0] }, // find document by session id
      {
        $push: {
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
          gps_altitude: sensorData.gps_altitude,
        },
      },
      { upsert: true, new: true, setDefaultsOnInsert: true }
    );
    console.log("COMMITED TO MONGODB.");
  } catch (error) {
    console.log("Error processing JSON:", error);
  }
}

async function startConsumer() {
  try {
    const connection = await amqp.connect(RABBITMQ_URL);
    const channel = await connection.createChannel();

    await channel.assertQueue(QUEUE_NAME, {durable: true}); // ensures the queue survives broker restarts

    console.log(`Waiting for messages in ${QUEUE_NAME}. To exit press CTRL+C`);

    channel.consume(
      QUEUE_NAME,
      async (msg) => {
        if (msg !== null) {
          // try{
          //   //console.log(msg);
          //   const messageContent = JSON.parse((msg.content).toString());
          //   console.log(messageContent);
          // } catch(e){
          //   console.log("here bitchass: " + e);
          // }
          const messageContent = JSON.parse((msg.content).toString());
          console.log(`[x] Received: ${messageContent}`);
          parse_and_send_json_to_database(messageContent);

          // Acknowledge the message
          channel.ack(msg);
        }
      },
      { noAck: false }
    );
    // ensure messages are acknowledged
  } catch (error) {
    console.error("Error starting consumer:", error);
  }
}

startConsumer();
