HOSTEL POWER - BEGINNER EDITION (SOFTWARE PROTOTYPE + FUTURE HARDWARE)

This project preserves your Hostel Power design, Firebase shared-room database, 5 custom ringtones, leaving-time alarms, and Warden Dashboard, while adding an interactive Room A-193 Light & Fan Control Panel. Physical ESP32 switching is included as Phase 2 / Future Scope.

HOW TO DEMONSTRATE RIGHT NOW (NO HARDWARE NEEDED)
1. Open index.html in Chrome/Edge (or host the folder on GitHub Pages / Netlify / Firebase Hosting so roommates can open it on their phones).
2. On the "Room A-193" tab, use Light ON/OFF, Fan ON/OFF, and BOTH OFF to demonstrate the interactive room control panel.
3. Open the "Room & Alarms" tab to register roommates (e.g. Prabi, Arun, Bala in Room A-193), set daily leaving times, and preview the 5 alarm ringtones.
   - When signed in on multiple phones, Light & Fan changes on the Room A-193 Control Panel sync live across all roommates' phones via Firebase!
4. Click "Warden Mode" at the bottom (or open index.html#admin) to demonstrate the hostel-wide dashboard, room status filters, and CSV export.
5. Open the "Future Scope" tab to present the ESP32 wiring diagram and Arduino code for future physical hardware integration.

INCLUDED FILES
- index.html             : Hostel Power web app (Control Panel + Room & Alarms + Future Scope + Admin)
- manifest.webmanifest   : PWA manifest
- sw.js                  : Service worker
- icon-192.png / 512.png : App icons
- firebase-config.js     : Firebase configuration
- WIRING_GUIDE.md        : Future Scope ESP32 wiring & troubleshooting guide
- esp32_code/            : Future Scope Arduino sketches (Stage 1 LED test + Stage 2 Wi-Fi control)
