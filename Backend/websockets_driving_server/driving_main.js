const WebSocket = require('ws');
const updateAndPrintErrors = require('./error_count_functions');

const PORT = 443;
const web_socket_server = new WebSocket.Server({ port: PORT });

const connected_clients = {};  // Use `const` to define global object safely

web_socket_server.on('connection', (web_socket) => {
  console.log('New client connected!');

  let clientId = null;

  web_socket.on('message', (message) => {
    let successfully_received;
    let jsonMessage;

    try {
      successfully_received = true;
      jsonMessage = JSON.parse(message.toString());
      updateAndPrintErrors(successfully_received);

      if (jsonMessage.type === 'register') {
        clientId = jsonMessage.id;
        connected_clients[clientId] = web_socket;
        console.log(`Client registered: ${clientId}`);
      } else if (jsonMessage.type === 'driving_commands') {
        const targetClient = connected_clients[jsonMessage.to];
        if (targetClient && targetClient.readyState === WebSocket.OPEN) {
          targetClient.send(JSON.stringify(jsonMessage));
          console.log(`Message sent from ${clientId} to ${jsonMessage.to}`);
        } else {
          console.log(`Client ${jsonMessage.to} not found or not open`);
        }
      }
    } catch (error) {
      successfully_received = false;
      console.error('WebSocket error:', error);
      updateAndPrintErrors(successfully_received);
      return;
    }
  });

  web_socket.on('close', () => {
    if (clientId) {
      delete connected_clients[clientId];
      console.log(`Client ${clientId} disconnected`);
    } else {
      console.log('Client disconnected ---');
    }
  });
});

console.log(`WebSocket server listening on port ${PORT}`);