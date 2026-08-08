# sakuraPresence plugin for PSP
PRX module version. Requires a **PSP-2000/3000/GO/Street/Vita** running **ARK-5** with "Use Extra Memory" set to forced to force the plugin into the spare 32MB of RAM.

# Installation
- Download the latest "sakuraPresence" release for PSP from Releases
- Copy "sakuraPresenceVSH" & "sakuraPresencePRX" folders as well as "sakuraPresence.ini" to "ms0:/seplugins"
- Modify "sakuraPresence.ini" to point at the IP/port of the system running sakuraPresence, as well as your preferred dashboard presence option at the end ("clear" to clear your Rich Presence, or "dashboard" to show that you're at the PSP dashboard while idle).
- On your PSP, go to Game -> Plugins Manager, then enable sakuraPresenceVSH as "VSH/XMB", and "sakuraPresencePRX" as "GAME" ("UMD/ISO" currently doesn't work for some unknown reason).
- Ensure that the first network available on your PSP is the network your sakuraPresence system is running on, as the plugin automatically connects in the background instead of asking the user!
- Restart your PSP, and voila! Upon starting your system or launching a game, depending on which plugins you've enabled,  you'll now see Discord Rich Presence for each game you launch!

## Working:
- Initializing first set network after game launch
- Sending presence data after network connect
- Simple status indicator icon in the bottom-right corner when presence data is sent successfully (white Discord icon) or unsuccessfully (red Discord icon)
- Running MOST games properly after sending presence data
## Not Working:
- Some games currently crash before reaching the main menu. Current list of non-working games:
- **Kingdom Hearts Birth By Sleep (USA)**, **Phantasy Star Portable (USA)**, **Grand Theft Auto: Chinatownn Wars**, **SSX On Tour**

## Roadmap:
- [ ] Move server IP and port to "ms0:/seplugins/sakuraPresence.ini" file (half-ready)
- [ ] Add WLAN switch detection so that the plugin immediately closes on launch if the WLAN switch is off.
- [ ] Get .PRX plugin to stop crashing some games somehow (probably tied with checklist item below this one)
- [ ] Reduce memory footprint to fit into PSP-1000 models
- [ ] Additional VSH menu plugin which automatically sets presence to "Dashboard (PSP)", with an optional toggle to clear current presence in the Settings menu(?)
