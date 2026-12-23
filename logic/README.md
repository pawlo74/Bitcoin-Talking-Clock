# Announcement logic

The C headers describe clock intervals, calendar phrases, price validation and halving announcements. Clip numbers refer to the local audio in the firmware. The ticker fixture is synthetic.

Run from this folder with a C compiler and cJSON installed via pkg-config.

```sh
set -e
for test in test_*.c; do
  cc "$test" $(pkg-config --cflags --libs libcjson) -lm -o ./test-runner
  ./test-runner
done
```
