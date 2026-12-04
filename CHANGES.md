# NIQUE-D0 – changes

The newest first. Pull requests put their notes under "## Unreleased", each point on one line (the notes go into the
Discord post as they are; `[minor]` / `[major]` on a line for a bigger version step, `<!-- no-announce -->` for no
post), and leave VERSION alone. After the merge into main the release is made by itself (auto-release.yml): it
raises the version, renames "## Unreleased" to it, builds the downloads into the release, and the website and the
Discord post follow.

## Unreleased

## 1.7.2
- The display now also shows what you turn on a MIDI controller (MIDI learn) or what host automation moves: name and value, just like turning a knob with the mouse.

## 1.7.1
- Fix: Phone remote times out on some Windows PCs. The QR code could carry the address of Windows' Mobile Hotspot instead of your Wi-Fi. The plugin now picks the Wi-Fi first, and a new Network button in the PHONE panel switches to the next address if your PC has several. (Thanks Mywpmusic for the report!)
- Fix: Fast swipes on the phone remote no longer make a knob jump back and forth on a busy Wi-Fi.

## 1.7.0
- New name: NIQUE D0 is now SÜDPOL 1A (files: SUEDPOL 1A). Your projects still open it, and your saved presets move over to the new folder by themselves. Thanks to the French user who told us what the old name means in French!

## 1.6.0
- The classic panel is back - the one you liked, in a new coat: SIGNAL ORANGE or PETROL. Switch between them with the two swatches beside PHONE at the bottom; your choice is saved with the project.
- The section names sit on tabs in the panel colour, the FREQ knob wears it too, and the LEDs and displays glow amber (orange) or ice blue (petrol).
- A pitch wheel beside the mod wheel, and in NORMAL the AMP ENV now sits next to the oscillators, the MOD ENV right beside the filter it drives.
- Small fixes: POLY / MONO / LEGATO no longer crowd the VOICE MODE name, and the ? button in 4:3 sits cleanly in the bottom strip.

## 1.5.3
- Fix: the window opens at the size you left it at again. The screen check from the last update shrank it too eagerly; now it only steps in when the window really would not fit on your screen. (Thanks Mywpmusic for the report!)

## 1.5.2
- Fix: the window no longer opens larger than your screen. A fresh install (or a size kept from a bigger screen) now opens at most about 86 % of the screen wide and 78 % high, so the title bar and the resize corner stay in reach - e.g. in Cubase. (Thanks jptoojptoo for the report!)

## 1.5.1
More real knobs: each one is now rendered pixel by pixel under a lamp - a turned aluminium top with its tool marks and the bright streak such a face throws, a knurled crown that glints on the lit side, a polished edge, an engraved line and a soft shadow. No two knobs quite alike. Sharp on any screen.

## 1.5.0
New look: POLAR - NIQUE D0's own design. Brushed blue-grey aluminium, ice-white print, turquoise LEDs and displays, machined aluminium knobs with a knurled rim (a turquoise collar on FREQ), machined keys, and a pitch wheel beside the mod wheel. A little dust and a lamp's reflection on the panel, as on a real instrument. The morph arc is now amber. Same sound, same controls, same places - your presets and both layouts (NORMAL and 4:3) stay as they are.

## 1.4.3
<!-- no-announce -->
- Some presets have new names (same sounds): SPITZE SOLO, FM KEYS.

## 1.4.2
- Larger print on the panel, easier to read, also on a 1080p screen; a long name next to the panel's edge (MST CLK) is no longer cut off.

## 1.4.1
<!-- no-announce -->
Fix: the phone remote connects at once - a phone browser's spare connections no longer hold it up, so no more scanning the QR code twice. The PHONE panel now says that Windows and the phone each ask once about network access.

## 1.4.0
New: TOOLTIPS. Hold the mouse over any knob, fader or button: its name and one line on what it does (the same words as in the new manual). New: the ? button: it opens the manual, and switches the tooltips off and on again (for all swtdr34mz plugins at once).

## 1.3.0
New: PHONE REMOTE. Click PHONE in the red strip at the bottom, switch it on and scan the QR code with your phone (same Wi-Fi). The phone gets the filter, both envelopes, the oscillator and the LFO, the effects, Arp / Hold and the presets - nothing to install. Windows may ask once about network access: allow it for private networks.
New: your own phone page: tap EDIT on the phone to choose what is on it - hide controls, add any other control of the plugin, move and rename them, pick knob, fader or list and make your own tabs. Saved on this computer; DEFAULT brings the original page back.

## 1.2.2
<!-- no-announce -->
New: a Mac installer (.pkg). Double-click it and the VST3, the AU and the standalone app go into the right folders - no copying and no Terminal (xattr) step any more. The first time, macOS asks once: System Settings -> Privacy & Security -> Open Anyway. Under Customize you can leave parts out.
Based on the installer Adrian Dantas (github.com/adriandantas) built for HYDRATE - thank you!

## 1.2.1
The top row tidied up: every name (PLAY, PROGRAM, STORE, LIKE, LIKES, INIT, MUTATE, RANDOM, PANIC, OVERSAMPLING, 4:3) now sits on one line, and every key and display below it on one line with the same middle - before, some names hugged the top edge and some sat under their key. The 4:3 layout's second row follows the same grid. Thanks for the feedback!

## 1.2.0
New: section zoom. Click a section's name (OSCILLATORS or FILTER; a small magnifier shows under the mouse) and that section fills the window, sharp and fully playable - handy on small screens and laptops. The X, ESC, a click beside it or on its name again brings back the whole panel. (The MPC version stays as it is.)

## 1.1.0
Sharing sounds made easy: the STORE window has two new buttons.
- **Folder** opens the folder with your own presets in Explorer, Finder or the file manager.
- **Import...** takes in presets from someone else: pick one or more `.nq0` files, or a `.zip` of them. They show up in the list right away; a preset you already have is not replaced.

## 1.0.5
After saving a sound of your own, the plugin now stays on it (before, Cubase, FL Studio and other VST3 hosts switched to another patch, so the new one had to be loaded again).

## 1.0.4
New: NIQUE D0 for Linux - VST3, LV2 and a standalone app (64-bit, built on Ubuntu 22.04). Checked with pluginval like the Windows version.

## 1.0.3
The window opens as large as you left it - also after closing and reopening the DAW (before, it came back at the smallest size). A new instance starts at the size you used last.
Saving your own sounds fixed: the save window now opens inside the plugin (before, it could open hidden behind the DAW's plugin window, so nothing got saved). If Windows keeps apps out of the Documents folder, your sounds are saved in AppData instead. A failed save now says so.

## 1.0.2
(see the release page on GitHub)
