const mongoose = require("mongoose");

const mine_data_schema = new mongoose.Schema({
  session_id: { type: String, required: true, unique: true }, // Timestamp as key
  time: { type: [Date], default: [] }, // Assuming timestamps for each data entry
  gps_latitude: { type: [String], default: [] },
  gps_longitude: { type: [String], default: [] },
  gps_altitude: { type: [Number], default: [] }
});

// const session_data = mongoose.model("session_data", robot_data_schema);

module.exports = mine_data_schema;