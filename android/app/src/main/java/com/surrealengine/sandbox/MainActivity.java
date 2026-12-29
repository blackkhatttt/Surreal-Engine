package com.surrealengine.sandbox;

import android.app.Activity;
import android.graphics.Color;
import android.graphics.Typeface;
import android.os.Bundle;
import android.view.Gravity;
import android.view.View;
import android.widget.Button;
import android.widget.LinearLayout;
import android.widget.ScrollView;
import android.widget.TextView;

public final class MainActivity extends Activity {
    static {
        System.loadLibrary("SurrealAndroid");
    }

    private TextView statusView;
    private TextView diagnosticView;
    private native boolean nativeStart();
    private native String nativeGetStatus();
    private native boolean nativeRunCoreCheck();
    private native void nativeStop();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);
        boolean started = nativeStart();
        buildScreen(started);
        refreshStatus();
    }

    private int dp(int value) {
        return Math.round(value * getResources().getDisplayMetrics().density);
    }

    private void buildScreen(boolean started) {
        int background = Color.rgb(12, 15, 23);
        int panel = Color.rgb(23, 29, 42);
        int accent = Color.rgb(91, 190, 255);

        LinearLayout root = new LinearLayout(this);
        root.setOrientation(LinearLayout.VERTICAL);
        root.setPadding(dp(24), dp(32), dp(24), dp(24));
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
        subtitle.setPadding(0, dp(8), 0, dp(24));
        root.addView(subtitle);

        TextView state = new TextView(this);
        state.setText(started ? "ENGINE INITIALIZED" : "ENGINE FAILED TO START");
        state.setTextColor(started ? Color.rgb(105, 225, 160) : Color.RED);
        state.setTextSize(15);
        state.setTypeface(Typeface.MONOSPACE, Typeface.BOLD);
        state.setPadding(dp(16), dp(16), dp(16), dp(16));
        state.setBackgroundColor(panel);
        root.addView(state);

        TextView section = new TextView(this);
        section.setText("RUNTIME DIAGNOSTICS");
        section.setTextColor(accent);
        section.setTextSize(12);
        section.setTypeface(Typeface.DEFAULT, Typeface.BOLD);
        section.setPadding(0, dp(24), 0, dp(8));
        root.addView(section);

        statusView = new TextView(this);
        statusView.setTextColor(Color.rgb(220, 228, 240));
        statusView.setTextSize(14);
        statusView.setTypeface(Typeface.MONOSPACE);
        statusView.setPadding(dp(16), dp(16), dp(16), dp(16));
        statusView.setBackgroundColor(panel);
        root.addView(statusView);

        Button checkButton = new Button(this);
        checkButton.setText("RUN CORE CHECK");
        checkButton.setOnClickListener(v -> runCoreCheck());
        root.addView(checkButton, new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT, dp(52)));

        Button refreshButton = new Button(this);
        refreshButton.setText("REFRESH STATUS");
        refreshButton.setOnClickListener(v -> refreshStatus());
        root.addView(refreshButton, new LinearLayout.LayoutParams(
            LinearLayout.LayoutParams.MATCH_PARENT, dp(52)));

        diagnosticView = new TextView(this);
        diagnosticView.setText("Core check has not been run.");
        diagnosticView.setTextColor(Color.LTGRAY);
        diagnosticView.setTextSize(12);
        diagnosticView.setPadding(0, dp(12), 0, dp(12));
        root.addView(diagnosticView);

        TextView footer = new TextView(this);
        footer.setText("Native C++ runtime  •  Vulkan renderer not integrated");
        footer.setTextColor(Color.GRAY);
        footer.setTextSize(11);
        footer.setGravity(Gravity.CENTER);
        footer.setPadding(0, dp(28), 0, 0);
        root.addView(footer);

        ScrollView scroll = new ScrollView(this);
        scroll.setFillViewport(true);
        scroll.addView(root);
        setContentView(scroll);
    }

    private void refreshStatus() {
        if (statusView != null) statusView.setText(nativeGetStatus());
    }

    private void runCoreCheck() {
        boolean passed = nativeRunCoreCheck();
        diagnosticView.setText(passed
            ? "PASS  •  Event dispatcher subscribe/publish/unsubscribe"
            : "FAIL  •  Core event dispatcher check");
        diagnosticView.setTextColor(passed
            ? Color.rgb(105, 225, 160) : Color.RED);
        refreshStatus();
    }

    @Override
    protected void onDestroy() {
        nativeStop();
        super.onDestroy();
    }
}
