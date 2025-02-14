const WebSocket = require('ws');
const updateAndPrintErrors = require('./error_count_functions');

const PORT = 443;
const web_socket_server = new WebSocket.Server({ port: PORT });



web_socket_server.on('connection', (web_socket) => {
  console.log('New client connected!!.');
  web_socket.on('message', (message) => {    
    let successfully_received;
    let jsonMessage;
    try{
      successfully_received = true;
      jsonMessage = JSON.parse(message.toString());
      updateAndPrintErrors(successfully_received);
    }
    catch(error){
      successfully_received = false;
      console.error('WebSocket error:', error);
      updateAndPrintErrors(successfully_received);
      return;
    }
    console.log('Received data:', jsonMessage);

    // web_socket.send("YOOOOOOOOOOOOO")

  });

  web_socket.on('close', () => {console.log('Client disconnected ---')});
});

console.log(`WebSocket server listening on port ${PORT}`);