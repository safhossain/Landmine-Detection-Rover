const WebSocket = require('ws');
const updateAndPrintErrors = require('./error_count_functions');

const PORT = 443;
const web_socket_server = new WebSocket.Server({ port: PORT });



web_socket_server.on('connection', (web_socket) => {
  console.log('New client connected!!.');
  web_socket.on('message', (message) => {    
    
    let jsonMessage;
    try{
      jsonMessage = JSON.parse(message.toString());
      updateAndPrintErrors(0);
    }
    catch(error){
      console.error('WebSocket error:', error);
      updateAndPrintErrors(1);
      return;
    }
    console.log('Received data:', jsonMessage);

    // web_socket.send("YOOOOOOOOOOOOO")

  });

  web_socket.on('close', () => {console.log('Client disconnected ---')});
});

console.log(`WebSocket server listening on port ${PORT}`);