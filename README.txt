HOSTEL POWER — ANDROID + iPHONE NATIVE APP SOURCE

IMPORTANT: This package is a cross-platform native-app SOURCE PROJECT, not a ready-made APK or iPhone install file. It replaces the website-only timer with device-scheduled local notifications using Capacitor. A phone's operating system can display these reminders while Hostel Power is closed or the screen is locked, provided notifications and required phone settings are enabled.

ALARM SOUND / RINGTONE OPTIONS
- Students can choose and preview one of five included original notification tones: Classic Bell, Digital Beep, Double Chime, Gentle Chime, and My Custom Tone.
- The selected tone is saved on that phone and used by the scheduled reminders. Changing the tone refreshes future reminders for that student on that phone.
- Android creates a separate notification channel for each tone because Android notification-channel sound settings cannot be changed after a channel is first created. If a student previously changed that channel's sound in Android Settings, the phone may continue to use the setting they chose there.
- iPhone notification sounds are bundled WAV files. iOS requires custom alert sounds to be on the device and shorter than 30 seconds; these included tones are short WAV files.
- This source version offers a choice of included custom tones. Importing an arbitrary MP3/M4A from Files as a locked-screen notification sound is not included; Android and iOS handle user-imported notification audio differently.
- The Preview button plays the selected sound while the app is open. The Test selected alarm sound button schedules a real device notification a few seconds later.

WHAT THE REMINDERS DO
- 5 minutes before the student's leaving time
- At the leaving time
- 2, 4, 6, 8 and 10 minutes after the leaving time (five follow-up reminders)
- The app schedules up to 8 days ahead (56 reminders maximum per student phone, under iOS's 64-pending-notification limit).
- The schedule is refreshed when the app is opened or returns to the foreground. It keeps an 8-day rolling window, so students should open the app at least once during that period.
- If the student marks the shared room OFF on this phone, today's remaining reminders are canceled; future days stay scheduled.
- When the app is open, a roommate's OFF update from Firebase also cancels today's remaining reminders on this phone.

IMPORTANT SHARED-ROOM LIMIT
If another roommate marks the room OFF while this student's app is completely closed, this phone cannot immediately know about that remote change using local notifications alone. It cancels the remaining reminders when this app next resumes and syncs with Firebase. To stop alarms immediately on every locked roommate phone, a separate server push setup (for example, Firebase Cloud Messaging plus a trusted server trigger) is required. Do not claim instant remote cancellation in a review until that is added.

PHONE LIMITATIONS
- Android: the user must allow notifications and grant the “Alarms & reminders” / exact-alarm special setting. Android battery-saving/Doze behavior and manufacturer settings can still affect delivery timing. The app uses exact scheduled notifications; it does not run a permanent background loop.
- iPhone: the user must allow notifications and Lock Screen/Sounds. iOS delivers scheduled local notifications while the app is not running, but Focus, Scheduled Summary, Silent mode, and the user's notification settings can affect sound or when the alert is shown. This is a notification alarm, not a system Clock alarm and cannot override Silent/Focus restrictions.
- The browser/GitHub Pages PWA version cannot provide the same dependable local scheduled reminders. The alarms require the native Android/iPhone build from this project.

PART A — WHAT YOU NEED
1. A Windows or Mac computer for Android builds, with Node.js 22 and Android Studio installed.
2. For iPhone builds, a Mac with Xcode is required. You cannot compile an iPhone app on Windows.
3. Internet access for installing the Capacitor packages once.
4. Your Firebase project config is already copied into firebase-config.js. Keep that file in the project and do not replace its values unless you are moving to another Firebase project.

PART B — BUILD AND RUN ON ANDROID (WINDOWS OR MAC)
1. Extract this ZIP to a normal folder (not inside the ZIP preview).
2. Open Command Prompt/Terminal in the extracted folder.
3. Run: npm install
4. Run: npm run android:add
   This creates the Android Studio project and adds the exact-alarm permission plus the notification sound resource.
5. Run: npm run sync:android
6. Run: npm run open:android
7. Android Studio opens. Connect an Android phone with USB debugging enabled, choose the phone, and press Run.
8. On the phone, allow notifications. When Android opens the Alarms & reminders settings page, enable it for Hostel Power and return to the app.
9. Sign in as the student, set a leaving time, tap “Enable / check phone alarms”, then tap “Test the alarm sound”. Lock the screen and check the test notification.

To make an APK in Android Studio: Build > Build Bundle(s) / APK(s) > Build APK(s). Android Studio will show the APK path when the build finishes.

PART C — BUILD AND RUN ON iPHONE (MAC ONLY)
1. On a Mac, extract the same ZIP and open Terminal in the folder.
2. Run: npm install
3. Run: npm run ios:add
4. Run: npm run sync:ios
5. Run: npm run open:ios
6. In Xcode, select the App target > Signing & Capabilities, choose your Apple development team, connect an iPhone, and press Run.
7. On the iPhone, allow notifications and enable Lock Screen and Sounds for Hostel Power. Choose and preview a ringtone, set the student's leaving time, then tap “Enable / check phone alarms”. Use “Test selected alarm sound” and lock the phone to test.

A distributable iPhone app normally requires Apple signing and distribution (for example, TestFlight). Xcode is needed to build and sign it.

PART D — UPDATING THE WEB VERSION
The existing GitHub Pages website can still be built with: npm install && npm run build
The deployable web files are in the dist folder (deploy the CONTENTS of dist, not the source folder). This web build remains useful for the admin/browser dashboard, but it does NOT gain native background alarms when opened in Safari/Chrome. The alarm feature requires the compiled Android/iOS app.


ADMIN ROOM-ON NOTIFICATIONS + PERMISSION SETUP
- After the warden enters the correct Admin PIN, Hostel Power asks for notification permission on that device. The admin dashboard monitors Firestore room records and sends a system notification when a room's Light or Fan changes/is found ON. The alert identifies the room and the student recorded as the person who switched it ON.
- The admin must sign in and leave the dashboard connected to receive live Firestore alerts. This version does not include a server-side push function, so it cannot notify an admin phone while the admin app/site is fully closed or disconnected. Always-on remote alerts require Firebase Cloud Messaging plus a trusted server/Cloud Function trigger and per-admin push registration.
- Student registration/profile selection asks for notification permission. When a student saves a leaving time in the native app, Android/iPhone notification permission is checked again and Android exact-alarm access is requested if missing.
- The operating system controls permissions. The app cannot silently set notifications or exact alarms to Allowed. A user must accept the notification prompt, and Android may require the user to turn on “Alarms & reminders” in system settings. If a permission was previously denied, re-enable it in the phone settings.
- On GitHub Pages/browser, admin alerts can display as browser system notifications while the site is open and signed in. Background/local scheduled student alarms still require the installed native Android/iOS build. iOS web notifications require the site to be added to the Home Screen and permission granted by a user tap; a remote push server is needed for delivery while closed.

FIREBASE CONNECTION FIX / TROUBLESHOOTING
- The Firebase web configuration is embedded as a fallback inside index.html, so the app no longer depends on the separate firebase-config.js file loading from a relative URL.
- The separate firebase-config.js files are still included in the project for reference and static hosting. The embedded fallback uses this project's existing web config: hostel-2c6da.
- The app's service-worker cache version has been changed. After deploying, close every Hostel Power browser tab, reopen the hosted link, and refresh once so the updated page and service worker are loaded.
- If the message now says "Firebase SDK did not load", the phone/browser cannot load the Firebase scripts from www.gstatic.com or has no internet connection.
- If the message shows "permission-denied", the Firebase config has loaded, but Firestore security rules are blocking reads or writes. The Firebase project owner must configure appropriate access rules; do not make the database publicly writable as a quick fix.
- If the message shows "not-found", open the Firebase Console for project hostel-2c6da and check that a Cloud Firestore database has been created.
- I cannot verify your live Firebase Console settings from this source ZIP. This update fixes the app's fragile config-file loading path; a live registration test is still required.

FIREBASE / ROOM LOGIC
- Student example: Prabi, Room A-193.
- Students in a shared room use one room document and appear together on the admin dashboard.
- A student's ON report is attributed to that student; an OFF report updates the shared appliance state for all members.
- Firebase config and room data structure are preserved from the prior project.


HARDWARE INTEGRATION — SINGLE PIR SENSOR PER ROOM (PLANNED)
The revised model uses one PIR motion sensor in each room, connected to an ESP32. The sensor/ESP32 is not connected to the app yet. Light/Fan ON and OFF selections remain software records; they do not operate or verify real appliances.

PLANNED FLOW
1. One PIR sensor detects movement in each room.
2. The room ESP32 sends motion/activity state over Wi-Fi to the shared database.
3. The Student App shows the student's room activity and reminders.
4. The separate Admin Portal shows room-wise activity and possible inactivity alerts.
5. A no-motion delay may flag a room as “Possibly vacant”; it is not proof nobody is present.

SENSOR LIMITATION
A PIR detects movement, not appliance power. A stationary person may not trigger it, so use an inactivity delay and manual override. PIR alone cannot confirm whether a light or fan is ON/OFF. Real electrical installation must be handled by a qualified electrician. Do not connect this prototype to 230V hostel wiring.

TECHNICAL NOTES
- The app uses Capacitor 8 and @capacitor/local-notifications 8.3+.
- Android exact alarms require SCHEDULE_EXACT_ALARM permission. The script scripts/patch-android-manifest.cjs adds it and copies all WAV files in assets/sounds into Android's res/raw folder after the Android project is generated.
- The same WAV files are also in public/ for previews and offline use. The script scripts/patch-ios-sounds.cjs also adds them to the iOS app target's Copy Bundle Resources phase, where iOS system notifications can find them.
- iOS uses Apple's local notification system through Capacitor. No Calendar import is used.
- For current platform requirements, consult the official Capacitor Local Notifications and Android alarm documentation.

ALARM SOUND OPTIONS
- Five built-in tones are included: Classic Bell, Digital Beep, Double Chime, Gentle Chime and Hostel Original.
- A student can upload an MP3, WAV, M4A, AAC or OGG file (up to 10 MB). The personal file is saved in this phone's local IndexedDB storage and can be previewed/used by alarms while the app is open.
- For locked-screen native notifications, Android/iPhone use one of the bundled built-in tones. A personal sound must be added to the native app bundle and the app rebuilt to use it as a system notification sound; uploading a file after installation does not change the native notification sound.


ADMIN LOGIN — SHARED PIN ACROSS DEVICES
- The first warden creates one shared 4–12 digit PIN one time.
- Firebase Authentication stores the shared admin identity; the PIN is not stored in localStorage or Firestore.
- Every admin device signs in with the exact same PIN. Other digits are rejected.
- The one-time setup button cannot overwrite an existing admin account.
- Before first use, the Firebase project owner must enable Authentication → Sign-in method → Email/Password for project hostel-2c6da. Follow ADMIN-SHARED-PIN-SETUP.txt.
- If the PIN is forgotten, the Firebase project owner must reset/delete the internal admin Authentication account before a new shared PIN can be created.
- This shared PIN gates the dashboard; production Firestore security rules should also enforce admin privileges.


STUDENT / ADMIN ACCESS
- Student interface: open index.html (or the main hosted app URL). There is no Admin tab or Admin option in the student interface.
- Warden interface: open the separate admin.html page in the same hosting folder, then sign in with the shared Admin PIN.
- After admin logout, the admin portal returns to its PIN login screen.
