const WebSocket = require('ws');
const PORT = 443;

const wss = new WebSocket.Server({ port: PORT });

console.log(`WebSocket server (to ESP) listening on port ${PORT}`);

wss.on('connection', (ws) => {
  console.log('ESP client connected.');

  // Immediately send a command upon connection
  sendCommand(ws);

  // Set an interval to send commands periodically (every 2 seconds)
  const intervalId = setInterval(() => {
    sendCommand(ws);
  }, 2000);

  ws.on('message', (message) => {
    const textMessage = message.toString();
    console.log('Received data:', textMessage);
  });

  ws.on('close', () => {
    console.log('ESP client disconnected.');
    clearInterval(intervalId);
  });

  ws.on('error', (error) => {
    console.error('Error on ESP client connection:', error);
    clearInterval(intervalId);
  });
});

function sendCommand(ws) {
  const commandData = {
    command: "update",
    timestamp: Date.now(),
    info: "This is a command from server to ESP"
  };
  const message = JSON.stringify(commandData);
  ws.send(message);
  console.log('Sent command:', message);
}
