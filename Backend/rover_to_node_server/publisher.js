require("dotenv").config();
const amqp = require('amqplib');
const express = require('express');
const updateAndPrintErrors = require('./error_count_functions');
const updateCountStats = require('./error_count_functions');
const printCountStats = require('./error_count_functions');
const app = express();
app.use(express.json());
const PORT = 3002;

async function sendMessage(queue_name, message) {
  const connection = await amqp.connect('amqp://localhost');
  const channel = await connection.createChannel();
  await channel.assertQueue(queue_name, { durable: true });
  channel.sendToQueue(queue_name, Buffer.from(message));
  console.log(`[>] Sent: ${message}`);
  await channel.close();
  await connection.close();
}
app.post('/data', async (req, res) => {
  console.log('Received data:', req.body);
  if(req.body != undefined){
    updateCountStats(0);
    printCountStats();
    await sendMessage('sensor_data', JSON.stringify(req.body));
    res.status(200).send('OK');
  }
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


app.get('/', (req, res) => {res.send('Server is running. Send a POST to /data to see results.')});

app.listen(PORT, () => {console.log(`Server listening on port ${PORT}`);});