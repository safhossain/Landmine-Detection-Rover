let counter = 0;
let errorCounter = 0;

function updateCountStats(type) {
  if (type === 0) {
    counter++;
  } else if (type === 1) {
    counter++;
    errorCounter++;
  }
}

function printCountStats() {
  console.log(`Success Count:\t${counter}`);
  console.log(`Error Count:\t${errorCounter}`);
  let total = counter + errorCounter;
  let errorRate = total ? (100 * errorCounter) / total : 0;
  console.log(`Error Rate:\t${errorRate.toFixed(2)}%`);
}

function updateAndPrintErrors(type){
    updateCountStats(type)
    printCountStats()
}


module.exports = updateAndPrintErrors;  // Export function
