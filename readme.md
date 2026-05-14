```bash
chinmai@LAPTOP-9C3694BK:/mnt/d/HTTP$ oha -n 50000  http://127.0.0.1:8000/index.html
Summary:
  Success rate: 100.00%
  Total:        10261.7521 ms
  Slowest:      35.6961 ms
  Fastest:      1.6875 ms
  Average:      10.2579 ms
  Requests/sec: 4872.4623

  Total data:   8.73 MiB
  Size/request: 183 B
  Size/sec:     870.76 KiB

Response time histogram:
   1.687 ms [1]     |
   5.088 ms [707]   |
   8.489 ms [8892]  |■■■■■■■■■
  11.890 ms [30102] |■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■■
  15.291 ms [9079]  |■■■■■■■■■
  18.692 ms [983]   |■
  22.093 ms [128]   |
  25.494 ms [63]    |
  28.894 ms [25]    |
  32.295 ms [8]     |
  35.696 ms [12]    |

Response time distribution:
  10.00% in 7.7566 ms
  25.00% in 8.8020 ms
  50.00% in 9.9953 ms
  75.00% in 11.5135 ms
  90.00% in 13.2093 ms
  95.00% in 14.2578 ms
  99.00% in 16.7949 ms
  99.90% in 25.4485 ms
  99.99% in 34.1310 ms


Details (average, fastest, slowest):
  DNS+dialup:   0.2270 ms, 0.0144 ms, 17.2541 ms
  DNS-lookup:   0.0042 ms, 0.0009 ms, 4.1879 ms

Status code distribution:
  [200] 50000 responses```