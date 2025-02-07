const express = require('express');
const http = require('http');
const WebSocket = require('ws');

const app = express();
const PORT = 3002;

const server = http.createServer(app);
const wss = new WebSocket.Server({ server, path: '/ws' });

wss.on('connection', (ws) => {
  console.log('WebSocket client connected');

  ws.on('message', (message) => {
    console.log('Received data:', message);
  });

  ws.on('close', () => {
    console.log('WebSocket client disconnected');
  });
});

app.get('/', (req, res) => {
  res.send('Server is running. WebSocket endpoint at /ws');
});

server.listen(PORT, () => {
  console.log(`Server listening on port ${PORT}`);
});
