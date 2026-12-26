// Hello World with a real screen instead of the text console.
// Import order matters: event_loop, then gui, then the gui/ views.

let eventLoop = require("event_loop");
let gui = require("gui");
let dialogView = require("gui/dialog");
let notify = require("notification");

let dialog = dialogView.makeWith({
    header: "Hello, World!",
    text: "Written in JavaScript",
    center: "Say hi",
});

// The center (OK) button blinks the LED. What a callback needs is passed as an
// extra subscribe() argument: mJS has no closures, so a function cannot see the
// variables of a function around it.
eventLoop.subscribe(dialog.input, function (_sub, button, notify) {
    if (button === "center") notify.blink("green", "long");
}, notify);

// Back leaves the script.
eventLoop.subscribe(gui.viewDispatcher.navigation, function (_sub, _item, eventLoop) {
    eventLoop.stop();
}, eventLoop);

gui.viewDispatcher.switchTo(dialog);
eventLoop.run();
