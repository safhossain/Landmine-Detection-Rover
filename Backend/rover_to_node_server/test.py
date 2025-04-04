import requests as r
from json import dumps
test_data = [
  ["12345abcd", 3421, 3310, 3498, 3372, 3400, 2.5, 27.3, 1012.4, 12.6, "2025-02-15T12:34:56Z", 43.6532, -79.3832, 112.5],
  ["12345abcd", 3550, 3602, 3587, 3529, 3567, 3.1, 28.1, 1010.8, 12.4, "2025-02-15T12:35:10Z", 43.6538, -79.3840, 113.2],
  ["789xyz", 3620, 3595, 3612, 3578, 3601, 3.3, 28.7, 1009.9, 12.2, "2025-02-15T12:35:25Z", 43.6545, -79.3851, 114.0]
]

res = r.post("http://localhost:3002/data", data= dumps(test_data[2]), headers = {"Content-Type": "application/json"})

print(res.text)