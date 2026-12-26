# NFC: NDEF URL tag

Generate and emulate an NFC tag that points to your own benign page.

Docs: [01 Software and payloads](../../docs/01-software-and-payloads.md#2-nfc--ndef-tag-emulation) | [Ethics and legal](../../docs/ethics-and-legal.md) | [Project README](../../README.md)

## Concepts

NFC tags store data as NDEF records. A URL record holds a URI prefix code (for example `0x04` for `https://`) plus the rest of the address. A phone that reads the tag offers to open the link, so the trust a user gives to a tag is the learning point.

## Files

- `make_ndef_url.py`: dependency-free generator of a Flipper `.nfc` file (Mifare Classic 1K layout) for a URL you give it.
- `own-page-ndef.nfc`: sample output for the placeholder `https://example.com/my-own-page`. Replace it with your own page.
- `rickroll.nfc`: generated example tag that points to a well-known meme video (see below).
- `rickroll-landing.nfc`: locally generated tag that points to your own GitHub Pages landing page with the video embedded (see below).
- `landing/index.html`: the landing page itself (single static file with one small inline script for the sound; no external assets).
- `landing/tune.mp3`: the tune the page plays, an unmodified third-party cover ("Never Gonna Give You Up (Astley) - Mega Man Style 8Bit Remix" by Chips 'N Cellos, CC BY-NC-SA 3.0, credited on the page). The license allows non-commercial use only, so keep the page non-commercial.
- `../../.nojekyll` (repository root): empty file so GitHub Pages serves the files as-is.

## Regenerate for your own URL

Run from the repository root. Use `python3` on macOS and Linux; on Windows `python` or `py` also works. Always put the URL in quotes.

```
python -I apps/nfc/make_ndef_url.py "https://your-own-page.example/test" [outfile]
```

The default output file is `apps/nfc/own-page-ndef.nfc` (next to the script). Pass a second argument to choose another file name. The URL must be printable ASCII without spaces; percent-encode anything else (for example `%20` for a space), otherwise the script exits with an error and writes nothing.

Copy the file to `SD Card/nfc/` on the Flipper, then use NFC > Saved > your file > Emulate, and tap your own phone. The `.nfc` text format varies between firmware versions, so verify the result: read or emulate the tag and check the phone shows the right URL. If your firmware rejects the file, create a Mifare Classic 1K on the device (Add Manually), save it and compare headers.

## Example: Rickroll tag

`apps/nfc/rickroll.nfc` is a generated example tag that points to a harmless meme URL (a classic rickroll video).

```bash
python -I apps/nfc/make_ndef_url.py "https://www.youtube.com/watch?v=dQw4w9WgXcQ" apps/nfc/rickroll.nfc
```

Emulate only toward your own phone, or a friend's who has agreed to the joke.

## Rickroll landing page (GitHub Pages)

This is your own transparent page: it shows an animated pixel dolphin and the message "You've been Rickrolled by my Flipper". The page tries to play the credited cover in `landing/tune.mp3` automatically (see below). Most phones block sound until you touch the page, so the first tap or scroll starts it; the Stop button turns it off. If the file cannot be played, an original chiptune plays instead (sound needs a phone that is not on silent; the iPhone ring/silent switch mutes Web Audio). The mp3 (about 2.7 MB) now loads when the page opens. Further down, "Want the real thing?" embeds the real video (YouTube may show an ad first). The dolphin and the fallback tune are original; the cover is a third-party work used under its license (CC BY-NC-SA 3.0). The phone shows your `github.io` address, not a hidden link.

Files shipped in the repository: `apps/nfc/landing/index.html`, `.nojekyll` (repository root). Generate `rickroll-landing.nfc` locally with `make_ndef_url.py`.

Enable Pages:

1. On GitHub open the repository > Settings > Pages.
2. Under Build and deployment, set Source to "Deploy from a branch".
3. Choose Branch `main`, folder `/ (root)`, then Save.
4. Wait 1-2 minutes and check that the "pages build and deployment" run succeeds in the Actions tab.
5. Open `https://xxzerogravityxx.github.io/flipper-zero-projects/apps/nfc/landing/` on your phone first, and tap the "Tap for your surprise" button.

Tags written with the previous landing-page address must be rewritten with the new URL above.

Notes:

- On a free plan Pages needs the repository to be public (private repositories need a paid plan). The page becomes public on the internet.
- No sound: phone on silent, volume down, or the button was not tapped. Raise the volume and tap the button again.
- If you fork or rename the repository, regenerate the tag with your own URL:

```bash
python -I apps/nfc/make_ndef_url.py "https://<your-user>.github.io/<your-repo>/apps/nfc/landing/" apps/nfc/rickroll-landing.nfc
```

Emulate only toward your own phone, or a friend's who has agreed to the joke.

### Add your own Rickroll cover (optional)

A cover is already added (`apps/nfc/landing/tune.mp3`, credited in the page's credit line, CC BY-NC-SA 3.0, non-commercial use only). To replace it, follow the steps below; the credit line is already visible, so edit its title, author, license and links instead of unhiding it.

- Use only a cover whose author explicitly allows reuse (for example CC BY or CC0), and download it only from where the author offers it.
- Caveat: the cover's license covers the arrangement or recording, but the song's composition belongs to its writers. Publishing any cover therefore carries some copyright risk, which you accept.
- Keep it short and small: MP3, ideally under 2 MB.
- Save it as `apps/nfc/landing/tune.mp3`.
- In `apps/nfc/landing/index.html` edit the credit line (title, author, license, link).
- Commit and push both files.

If `tune.mp3` is missing or cannot be played, the page plays the original fallback tune and the status line says so.

## Test it on your Flipper

- SD folder: `SD Card/nfc/` (the card is `/ext/` on the device).
- Menu path: NFC > Saved > your file > Emulate. Back stops emulation.
- Safety: phone NFC on and unlocked; own phone or a consenting friend's only.
- Full steps: [Testing on a real Flipper: NFC](../../docs/testing-on-device.md#nfc-own-page-and-rickroll).

## Boundaries

- Only your own tag emulation, your own benign page and your own phone.
- No deceptive pages or fake "your phone is hacked" screens aimed at others.
- Do not leave tags in public or on other people's property.

## Defensive takeaways

- Do not tap unknown NFC tags or stickers.
- Inspect a tag with a reader app that shows the record before opening it.
- Check the URL in the prompt and keep your OS updated.
