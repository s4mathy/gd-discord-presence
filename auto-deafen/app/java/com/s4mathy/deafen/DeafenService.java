package com.s4mathy.deafen;

import android.app.Notification;
import android.os.Handler;
import android.os.Looper;
import android.service.notification.NotificationListenerService;
import android.service.notification.StatusBarNotification;
import android.util.Log;

import java.net.DatagramPacket;
import java.net.DatagramSocket;
import java.net.InetAddress;
import java.net.InetSocketAddress;
import java.nio.charset.StandardCharsets;

/** Pulsa "Ensordecer" en la notificacion de llamada de Discord cuando lo pide el mod. */
public class DeafenService extends NotificationListenerService {
    static final int PORT = 47654;
    private static final String TAG = "AutoDeafen";

    private final Handler main = new Handler(Looper.getMainLooper());
    private volatile DatagramSocket socket;
    private volatile boolean connected;

    // Solo se devuelve el audio si fuimos nosotros quienes ensordecimos
    private boolean weDeafened;
    private int index = -1;
    private boolean labelChanges;

    @Override
    public void onListenerConnected() {
        connected = true;
        if (socket == null) new Thread(this::listen, "auto-deafen").start();
    }

    @Override
    public void onListenerDisconnected() {
        close();
    }

    @Override
    public void onDestroy() {
        close();
        super.onDestroy();
    }

    private void close() {
        connected = false;
        DatagramSocket s = socket;
        socket = null;
        if (s != null) s.close();
    }

    private void listen() {
        try (DatagramSocket s = new DatagramSocket(null)) {
            s.setReuseAddress(true);
            s.bind(new InetSocketAddress(InetAddress.getByName("127.0.0.1"), PORT));
            socket = s;
            byte[] buf = new byte[64];
            while (connected) {
                DatagramPacket p = new DatagramPacket(buf, buf.length);
                s.receive(p);
                String cmd = new String(p.getData(), 0, p.getLength(), StandardCharsets.UTF_8);
                main.post(() -> {
                    String answer = handle(cmd);
                    Log.i(TAG, cmd + " -> " + answer);
                    byte[] out = answer.getBytes(StandardCharsets.UTF_8);
                    new Thread(() -> {
                        try { s.send(new DatagramPacket(out, out.length, p.getSocketAddress())); }
                        catch (Exception ignored) {}
                    }).start();
                });
            }
        } catch (Exception e) {
            Log.w(TAG, "socket: " + e);
        } finally {
            socket = null;
        }
    }

    private static boolean isDeafenLabel(CharSequence title) {
        if (title == null) return false;
        String t = title.toString().trim();
        return t.equalsIgnoreCase("Ensordecer") || t.equalsIgnoreCase("Deafen");
    }

    /** Respuestas: "ok ..." o "error ..." (el mod muestra los errores). */
    private String handle(String cmd) {
        try {
            if (cmd.equals("ping")) return "ok ping";
            Notification call = findCall();
            if (call == null) {
                weDeafened = false;
                return "error No estas en una llamada de Discord";
            }
            Notification.Action[] actions = call.actions;
            if (cmd.equals("deafen")) {
                for (int i = 0; i < actions.length; i++) {
                    if (isDeafenLabel(actions[i].title)) {
                        actions[i].actionIntent.send();
                        weDeafened = true;
                        index = i;
                        return "ok deafen";
                    }
                }
                return weDeafened ? "ok deafen" : "ok ya estabas ensordecido";
            }
            if (cmd.equals("undeafen")) {
                if (!weDeafened || index < 0 || index >= actions.length) return "ok nada";
                weDeafened = false;
                boolean stillSaysDeafen = isDeafenLabel(actions[index].title);
                if (!stillSaysDeafen) labelChanges = true;
                // Si Discord cambia el texto y vuelve a decir "Ensordecer", ya lo quitaste a mano
                else if (labelChanges) return "ok nada";
                actions[index].actionIntent.send();
                return "ok undeafen";
            }
            return "error orden desconocida";
        } catch (Exception e) {
            return "error " + e.getMessage();
        }
    }

    private Notification findCall() {
        for (StatusBarNotification sbn : getActiveNotifications()) {
            if (!"com.discord".equals(sbn.getPackageName())) continue;
            Notification n = sbn.getNotification();
            // La notificacion de voz es la unica fija con tres botones
            if (n.actions != null && n.actions.length >= 3 && sbn.isOngoing()) return n;
        }
        return null;
    }
}
