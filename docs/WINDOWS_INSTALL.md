# Windows install and remote tablet

The Windows ZIP contains `EFB-XP-Setup.exe` and `EFB-XP-Remote.exe`.

1. Close X-Plane and run `EFB-XP-Setup.exe`.
2. Select the X-Plane 12 `Resources\plugins` folder when prompted. The installer places the plugin in `EFB-XP` and installs the remote launcher separately.
3. Start X-Plane, enable **Settings > Local Connect**, and leave the simulator running.
4. Open **EFB-XP Remote** from the desktop or Start menu. Enter the HTTPS address displayed in X-Plane, such as `https://192.168.1.20:8443`.
5. The launcher opens the full tablet in your default browser. If the browser warns about the simulator's self-signed TLS certificate, continue only when you recognize the simulator computer and address. Enter the pairing code shown in X-Plane.

The launcher only opens HTTPS links to private IPv4 addresses. It does not install a certificate, disable browser certificate checks, or store the address or pairing token. The browser keeps the paired-device token in its local storage. Mouse, touch, scroll, and supported keyboard input are sent over the existing authenticated Local Connect WebSocket.

Local Connect also retains its responsive semantic flight and Dispatch overview. The tablet view mirrors the current in-game screen and forwards supported input; it is a remote control surface, not a separate Windows implementation of every EFB-XP feature.

Code signing is not configured for this project. The installer and launcher are unsigned, so Windows SmartScreen may display an unknown-publisher warning. This package has not been runtime-tested in X-Plane; installation and tablet interaction still need an X-Plane runtime check.
