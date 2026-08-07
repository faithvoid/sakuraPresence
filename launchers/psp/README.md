# sakuraPresencePRX (plugin version)
PRX module version. Requires a **PSP-2000/3000/GO/Street/Vita** running **ARK-5** with "Use Extra Memory" set to forced to force the plugin into the spare 32MB of RAM.

## Working:
- Initializing network state after game launch
- Sending presence data after network connect
- Logging to memory card
- Running MOST games properly after sending presence data
## Not Working:
- Some games currently crash before reaching the main menu. Current list of non-working games: **Kingdom Hearts Birth By Sleep (USA)**

## Roadmap:
- [ ] Move server IP and port to "ms0:/seplugins/sakuraPresence/config.txt" file
- [ ] Get .PRX plugin to stop crashing some games
- [ ] Reduce memory footprint to fit into PSP-1000 models
- [ ] Additional VSH menu plugin which automatically sets presence to "Dashboard (PSP)", with an optional toggle to clear current presence in the Settings menu.
