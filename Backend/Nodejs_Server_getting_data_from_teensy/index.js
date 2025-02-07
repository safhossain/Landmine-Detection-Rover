const express = require('express');
const app = express();
const PORT = 3002;

app.use(express.json());

let counter = 0;
let errorCounter = 0;
let errorRate = 0;

// This endpoint receives POST requests at /data
app.post('/data', (req, res) => {
  console.log('Received data:', req.body);
  updateCountStats(0);
  printCountStats();
  res.status(200).send('OK');
});

app.use((err, req, res, next) => {
  updateCountStats(1);
  if (err instanceof SyntaxError && 'body' in err) {
    console.error('Bad JSON:', err.message);
    printCountStats();
    return res.status(400).send({ error: 'Invalid JSON' });
  }  
  printCountStats();
  res.status(500).send({ error: 'Something went wrong' });
});

app.get('/', (req, res) => {
  res.send('Server is running. Send a POST to /data to see results.');
});

app.listen(PORT, () => {
  console.log(`Server listening on port ${PORT}`);
});

function updateCountStats(x){
  switch(x){
    case 0:
      counter++;
      break;
    case 1:
      counter++;
      errorCounter++;
      break;
    default:
      break;    
  }
}

function printCountStats(){
  console.log(`Success Count:\t${counter}`);
  console.log(`Error Count:\t${errorCounter}`);
  if ((counter > 0 ) || (errorCounter > 0)){
    errorRate = 100 * errorCounter/(errorCounter+counter);
  }
  console.log(`Error Rate:\t${errorRate.toFixed(2)}%`);
}