package com.s4mathy.deafen;

import android.app.Activity;
import android.app.AlertDialog;
import android.app.Application;
import android.content.ComponentName;
import android.content.ContentProvider;
import android.content.ContentValues;
import android.content.Intent;
import android.database.Cursor;
import android.net.Uri;
import android.os.Bundle;
import android.provider.Settings;
import android.view.View;
import android.view.ViewGroup;
import android.widget.Button;
import android.widget.LinearLayout;

/** Anade el boton de auto deafen a la pantalla principal sin tocar el codigo original. */
public class Setup extends ContentProvider implements Application.ActivityLifecycleCallbacks {
    private static final String TAG = "auto-deafen-button";

    @Override
    public boolean onCreate() {
        ((Application) getContext().getApplicationContext()).registerActivityLifecycleCallbacks(this);
        return true;
    }

    private static boolean enabled(Activity a) {
        String list = Settings.Secure.getString(a.getContentResolver(), "enabled_notification_listeners");
        String me = new ComponentName(a, DeafenService.class).flattenToString();
        return list != null && list.contains(me);
    }

    @Override
    public void onActivityResumed(Activity a) {
        if (!a.getClass().getName().endsWith(".MainActivity")) return;
        ViewGroup content = a.findViewById(android.R.id.content);
        Button button = content.findViewWithTag(TAG);
        if (button == null) {
            View original = content.getChildAt(0);
            if (original == null) return;
            content.removeView(original);
            LinearLayout column = new LinearLayout(a);
            column.setOrientation(LinearLayout.VERTICAL);
            column.setFitsSystemWindows(true);
            column.addView(original, new LinearLayout.LayoutParams(-1, 0, 1f));
            button = new Button(a);
            button.setTag(TAG);
            column.addView(button, new LinearLayout.LayoutParams(-1, -2));
            content.addView(column, new ViewGroup.LayoutParams(-1, -1));
            button.setOnClickListener(v -> explain(a));
        }
        button.setText(enabled(a) ? "Auto deafen: ACTIVADO" : "Activar auto deafen");
    }

    private void explain(Activity a) {
        new AlertDialog.Builder(a)
            .setTitle("Auto deafen")
            .setMessage("Para pulsar Ensordecer por ti, la app necesita el acceso a notificaciones. "
                + "Solo usa la notificacion de llamada de Discord.\n\n"
                + "En la pantalla que se abre, activa GD Discord RPC. Para apagarlo, desactivalo ahi mismo.\n\n"
                + "Si sale en gris (Ajuste restringido): Ajustes > Aplicaciones > GD Discord RPC > "
                + "menu de tres puntos > Permitir ajustes restringidos.")
            .setPositiveButton("Abrir ajustes", (d, w) ->
                a.startActivity(new Intent(Settings.ACTION_NOTIFICATION_LISTENER_SETTINGS)))
            .setNegativeButton("Cerrar", null)
            .show();
    }

    @Override public void onActivityCreated(Activity a, Bundle b) {}
    @Override public void onActivityStarted(Activity a) {}
    @Override public void onActivityPaused(Activity a) {}
    @Override public void onActivityStopped(Activity a) {}
    @Override public void onActivitySaveInstanceState(Activity a, Bundle b) {}
    @Override public void onActivityDestroyed(Activity a) {}

    @Override public Cursor query(Uri u, String[] p, String s, String[] a, String o) { return null; }
    @Override public String getType(Uri u) { return null; }
    @Override public Uri insert(Uri u, ContentValues v) { return null; }
    @Override public int delete(Uri u, String s, String[] a) { return 0; }
    @Override public int update(Uri u, ContentValues v, String s, String[] a) { return 0; }
}
