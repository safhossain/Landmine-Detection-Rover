let message_stats = {
  "success_count": 0,
  "error_count": 0,
  "total_count": 0,
  "error_rate": 0
}

function updateCountStats(is_message_received_successfully) {
  if (is_message_received_successfully) {
    message_stats["success_count"]++;
    message_stats["total_count"]++;
  } else{
    message_stats["total_count"]++;
    message_stats["error_count"]++;
  }
}

function printCountStats() {
  console.log(`Success Count:\t${message_stats["success_count"]}`);
  console.log(`Error Count:\t${message_stats["error_count"]}`);
  message_stats["errorRate"] = message_stats["total_count"] ? (100 * message_stats["error_count"]) / message_stats["total_count"] : 0;
  console.log(`Error Rate:\t${message_stats["errorRate"].toFixed(2)}%`);
}

function updateAndPrintErrors(is_message_received_successfully){
    updateCountStats(is_message_received_successfully)
    printCountStats()
}


module.exports = updateAndPrintErrors;  // Export function
module.exports = printCountStats;
module.exports = updateCountStats;
