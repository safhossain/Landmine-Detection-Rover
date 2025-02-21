const session_data = require('./robot_database_schema');
const updateAndPrintErrors = require('./error_count_functions');


require("dotenv").config();           // Import environment variables
const cors = require("cors");         // Import Cross Origin Resource Sharing.
const express = require('express');   // Import Express
const mongoose = require("mongoose"); // Import Mongoose
const {DateTime} = require("luxon")   // Import Luxon.js for Time Stamping


// environment variables
const mongo_db_api = process.env.MONGO_DB_API
const PORT = process.env.PORT || 3002
const now = DateTime.now()
now.toFormat('yyyy-LLL-dd-HHmm')

const app = express();
app.use(express.json());

// access-control-allow-credentials:true
const cors_options = {origin: "*", credentials: true, optionSuccessStatus: 200};
app.use(cors(cors_options));

// Connect to mongo db
mongoose.connect(mongo_db_api); 
const robot_model = mongoose.model('robot', session_data);

function create_session_in_database(){
  
}


async function parse_and_send_json_to_database(request_from_robot){
  parsed_robot_data = {
    "session_id": request_from_robot["body"][0],
    "front_right_wheel":parseFloat(request_from_robot["body"][1]),
    "front_left_wheel":parseFloat(request_from_robot["body"][2]),
    "back_right_wheel":parseFloat(request_from_robot["body"][3]),
    "back_left_wheel":parseFloat(request_from_robot["body"][4]),
    "average_rpm":parseFloat(request_from_robot["body"][5]),
    "robot_speed":parseFloat(request_from_robot["body"][6]),
    "temperature":parseFloat(request_from_robot["body"][7]),
    "pressure":parseFloat(request_from_robot["body"][8]),
    "battery_voltage":parseFloat(request_from_robot["body"][9]),
    "time":request_from_robot["body"][10],
    "gps_latitude":request_from_robot["body"][11],
    "gps_longitude":request_from_robot["body"][12],
    "gps_altitude":parseFloat(request_from_robot["body"][13])
  }



  try{
    // update the database 
    const updatedItem = await Item.findOneAndUpdate(
        {"session_id": request["body"][0]},
        { $push: parsed_robot_data },
        { upsert: true, new: true, setDefaultsOnInsert: true }
      );
  }
  catch(error){
    console.log(console.error)
  }
}


app.get('/', (req, res) => {res.send('Server is running. Send a POST to /data to see results.');});
app.listen(PORT, () => {console.log(`Server listening on port ${PORT}`);});


// This endpoint receives POST requests at /data
app.post('/data', (req, res) => {
  let successfully_received = true;
  console.log('Received data:', req.body);
  updateAndPrintErrors(successfully_received);
  res.status(200).send('OK');
  parse_and_send_json_to_database(req.body);

});

app.use((err, req, res, next) => {
  let successfully_received = false;
  updateAndPrintErrors(successfully_received);
  if (err instanceof SyntaxError && 'body' in err) {
    console.error('Bad JSON:', err.message);
    return res.status(400).send({ error: 'Invalid JSON' });
  }  
  res.status(500).send({ error: 'Something went wrong' });
});



