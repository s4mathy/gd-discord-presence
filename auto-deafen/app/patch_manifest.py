import sys
from pathlib import Path

p = Path(sys.argv[1])
s = p.read_text(encoding="utf-8")
assert s.count("</application>") == 1 and "com.s4mathy.deafen" not in s
extra = """    <provider android:name="com.s4mathy.deafen.Setup" android:authorities="com.malikhw.gddiscordrpc.autodeafen" android:exported="false"/>
        <service android:name="com.s4mathy.deafen.DeafenService" android:label="GD Discord RPC" android:exported="true" android:permission="android.permission.BIND_NOTIFICATION_LISTENER_SERVICE">
            <intent-filter>
                <action android:name="android.service.notification.NotificationListenerService"/>
            </intent-filter>
        </service>
    </application>"""
p.write_text(s.replace("</application>", extra), encoding="utf-8")
