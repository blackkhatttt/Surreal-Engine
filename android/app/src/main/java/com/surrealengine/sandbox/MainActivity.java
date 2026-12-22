package com.surrealengine.sandbox;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.Typeface;
import android.os.Bundle;
import android.view.Gravity;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

public final class MainActivity extends Activity {
    static {
        System.loadLibrary("SurrealAndroid");
    }

    private TextView statusView;
    private native boolean nativeStart();
    private native String nativeGetStatus();
    private native void nativeStop();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        boolean started = nativeStart();
        buildScreen(started);
        refreshStatus();
    }

    private void buildScreen(boolean started) {
        int background = Color.rgb(12, 15, 23);
        int panel = Color.rgb(23, 29, 42);
        int accent = Color.rgb(91, 190, 255);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(28, 36, 28, 28);
        root.setBackgroundColor(background);

        TextView title = new TextView(this);
        title.setText("SURREAL ENGINE");
        title.setTextColor(Color.WHITE);
        title.setTextSize(25);
        title.setTypeface(Typeface.DEFAULT, Typeface.BOLD);
        root.addView(title);

        TextView subtitle = new TextView(this);
        subtitle.setText("ANDROID SANDBOX  /  CORE 0.2.0");
        subtitle.setTextColor(accent);
        subtitle.setTextSize(12);
        subtitle.setPadding(0, 8, 0, 28);
        root.addView(subtitle);

        TextView state = new TextView(this);
        state.setText(started ? "ENGINE INITIALIZED" : "ENGINE FAILED TO START");
        state.setTextColor(started ? Color.rgb(105, 225, 160) : Color.RED);
        state.setTextSize(16);
        state.setTypeface(Typeface.MONOSPACE, Typeface.BOLD);
        state.setPadding(18, 18, 18, 18);
        state.setBackgroundColor(panel);
        root.addView(state);

        statusView = new TextView(this);
        statusView.setTextColor(Color.rgb(220, 228, 240));
        statusView.setTextSize(14);
        statusView.setTypeface(Typeface.MONOSPACE);
        statusView.setPadding(18, 20, 18, 20);
        root.addView(statusView);

        TextView footer = new TextView(this);
        footer.setText("Surreal Engine • Native C++ runtime");
        footer.setTextColor(Color.GRAY);
        footer.setTextSize(11);
        footer.setGravity(Gravity.CENTER);
        footer.setPadding(0, 28, 0, 0);
        root.addView(footer);

        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        scroll.addView(root);
        setContentView(scroll);
    }

    private void refreshStatus() {
        if (statusView != null) statusView.setText(nativeGetStatus());
    }

    @Override
    protected void onDestroy() {
        nativeStop();
        super.onDestroy();
    }
}
