const mongoose = require("mongoose");

const robot_data_schema = new mongoose.Schema({
  session_id: { type: String, required: true, unique: true }, // Timestamp as key
  front_right_wheel: { type: [Number], default: [] },
  front_left_wheel: { type: [Number], default: [] },
  back_right_wheel: { type: [Number], default: [] },
  back_left_wheel: { type: [Number], default: [] },
  average_rpm: { type: [Number], default: [] },
  robot_speed: { type: [Number], default: [] },
  temperature: { type: [Number], default: [] },
  pressure: { type: [Number], default: [] },
  battery_voltage: { type: [Number], default: [] },
  time: { type: [Date], default: [] }, // Assuming timestamps for each data entry
  gps_latitude: { type: [String], default: [] },
  gps_longitude: { type: [String], default: [] },
  gps_altitude: { type: [Number], default: [] }
});

// const session_data = mongoose.model("session_data", robot_data_schema);

module.exports = robot_data_schema;