// Hello World for the Flipper Zero JavaScript runner.
// Copy to SD Card/apps/Scripts/, then run it from Apps > Scripts,
// or from a PC: python ../pc/run_js.py hello_world.js

let notify = require("notification");
let flipper = require("flipper");

print("Hello, World!");
print("I am", flipper.getName());
print("Battery:", flipper.getBatteryCharge(), "%");

for (let i = 3; i > 0; i--) {
    print("Blink", i);
    notify.blink("green", "long");
    delay(500);
}

notify.success();
print("Bye!");
