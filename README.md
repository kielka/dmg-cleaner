```
zig build-exe main.zig -O ReleaseSafe -lc --name dmg-cleaner
nohup ./dmg-cleaner > /tmp/dmg-cleaner.log 2>&1 &
disown
```

```
# pgrep -l dmg-cleaner
# pkill dmg-cleaner
```
