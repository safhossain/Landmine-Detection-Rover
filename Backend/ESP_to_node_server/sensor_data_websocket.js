const WebSocket = require('ws');
const PORT = 443;

const wss = new WebSocket.Server({ port: PORT });

let counter = 0;
let errorCounter = 0;

wss.on('connection', (ws) => {
  console.log('New client connected!!.');

  ws.on('message', (message) => {
    const textMessage = message.toString();
    console.log('Received data:', textMessage);
    updateCountStats(0);
    printCountStats();    
    // ws.send('Data received.');
  });

  ws.on('close', () => {
    console.log('Client disconnected ---');
  });

  ws.on('error', (error) => {
    console.error('WebSocket error:', error);
    updateCountStats(1);
    printCountStats();
  });
});

console.log(`WebSocket server listening on port ${PORT}`);

function updateCountStats(type){
  if (type === 0) {
    counter++;
  } else if (type === 1) {
    counter++;
    errorCounter++;
  }
}

function printCountStats(){
  console.log(`Success Count:\t${counter}`);
  console.log(`Error Count:\t${errorCounter}`);
  let total = counter + errorCounter;
  let errorRate = total ? 100 * errorCounter / total : 0;
  console.log(`Error Rate:\t${errorRate.toFixed(2)}%`);
}