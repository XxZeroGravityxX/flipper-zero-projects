# Ethics and Legal

Docs index: [README.md](./README.md) | Project overview: [../README.md](../README.md)

This is the gateway document. Read it before any other guide. Next step: [lab-setup.md](./lab-setup.md).

## Authorized-use principles

1. **Own equipment only.** Experiment on devices you own, or on devices whose owner has given you written permission to test.
2. **Controlled environment.** Whenever you transmit, or interact with another device, do it in an RF-isolated space (Faraday bag, screen room) or on your own isolated network.
3. **Understand and defend.** The purpose of every experiment is to learn how a protocol works and how to detect and mitigate its abuse.
4. **No collateral effects.** Your experiment must not affect neighbors, public spaces, shared networks or anyone else's property.
5. **Minimum necessary.** Use the least power, the shortest transmissions and the simplest payloads that demonstrate the concept.
6. **Disclose responsibly.** If you find a real weakness in a product, report it to the vendor through its disclosure channel instead of publishing a working exploit.

## The own-equipment rule

"Own" means you bought it and control it, or you hold written authorization from the owner that names the device and the type of testing. A device lent by a friend, a shared office machine, a neighbor's gate and a car in a parking lot are not yours to test.

## Controlled environment and RF isolation

- Use a Faraday bag or box for tests that transmit to your own test devices.
- Use a spare test phone and an isolated router or SSID that is not connected to your main network or the internet.
- Check that your test really is isolated, for example by confirming the test phone sees nothing outside the bag.
- Keep transmission short and low power. See [lab-setup.md](./lab-setup.md) for a full test bench and checklist.

## Legal facts

This is general information, not legal advice. Laws differ by country; check your local law before transmitting or accessing any system.

### Jamming and interference

- In the United States, the Communications Act Sec. 302(b) bars marketing jammers, and Sec. 333 bars willful or malicious interference with radio communications. The FCC treats blocking Wi-Fi under Sec. 333. See the [FCC jammer enforcement page](https://www.fcc.gov/general/jammer-enforcement).
- 47 CFR 15.19(a)(3): Part 15 devices must not cause harmful interference and must accept any interference received. See [47 CFR 15.19](https://www.law.cornell.edu/cfr/text/47/15.19).
- Intentional Wi-Fi or radio jamming is illegal. Many other countries have equivalent rules.

### Unauthorized computer access

- Unauthorized access to a computer may be a crime, for example under the US Computer Fraud and Abuse Act (CFAA), the UK Computer Misuse Act 1990 and local equivalents.
- Never run HID (BadUSB) payloads on machines you do not own or have written permission to test.

### Sub-GHz transmission

- Allowed frequencies, power levels and duty cycles vary by region (for example 315, 433, 868 and 915 MHz bands are regulated differently).
- The Flipper Zero restricts some frequencies by region in official firmware. Custom firmware may remove those restrictions, which moves legal responsibility to you.
- Transmit only where it is permitted, and only to equipment you own.

### Replay and rolling codes

Fixed (static) codes can be replayed. Rolling codes such as KeeLoq resist naive replay but have documented weaknesses, for example RollJam-style capture-and-replay. "More resistant" does not mean "secure." See [Rolling code](https://en.wikipedia.org/wiki/Rolling_code).

## What this repo will NOT help you do

- Attack strangers' devices or networks.
- Open, unlock or start other people's vehicles, garages or doors.
- Jam, block or interfere with radio communications, including Wi-Fi and Bluetooth.
- Phish, deceive or frighten people (for example fake "your phone is hacked" pages).
- Deny service to anyone, including with advertising floods in public places.
- Operate other people's displays, televisions or devices in public spaces.
- Run payloads on machines you do not own or have permission to test.

## Disclaimer

The content is educational. You are fully responsible for how you use it, for compliance with local law and for any consequences. Third-party firmware and apps carry their own warranty and legal implications.

## Official resources

- [Flipper Zero documentation](https://docs.flipper.net/zero)
- [Flipper official site](https://flipper.net/)
- [Official firmware](https://github.com/flipperdevices/flipperzero-firmware)
