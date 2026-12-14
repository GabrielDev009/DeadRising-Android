
package com.gabrieldead.risingandroid;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.view.ViewGroup;
import android.widget.ScrollView;
import android.widget.TextView;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("native-lib");
    }

    private native String getNativeStatus();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        ScrollView scrollView = new ScrollView(this);
        scrollView.setFillViewport(true);
        scrollView.setBackgroundColor(Color.rgb(20, 20, 20));

        TextView screen = new TextView(this);
        screen.setText(getNativeStatus());
        screen.setTextColor(Color.WHITE);
        screen.setTextSize(16);
        screen.setGravity(Gravity.TOP | Gravity.START);
        screen.setPadding(24, 24, 24, 24);
        screen.setTextIsSelectable(true);

        scrollView.addView(
            screen,
            new ScrollView.LayoutParams(
                ViewGroup.LayoutParams.MATCH_PARENT,
                ViewGroup.LayoutParams.WRAP_CONTENT
            )
        );

        setContentView(scrollView);
    }
}
