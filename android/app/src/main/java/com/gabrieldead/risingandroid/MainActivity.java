
package com.gabrieldead.risingandroid;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.TextView;

public class MainActivity extends Activity {

    static {
        System.loadLibrary("native-lib");
    }

    private native String getNativeStatus();

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        TextView screen = new TextView(this);
        screen.setText(getNativeStatus());
        screen.setTextColor(Color.WHITE);
        screen.setTextSize(22);
        screen.setGravity(Gravity.CENTER);
        screen.setBackgroundColor(Color.rgb(20, 20, 20));

        setContentView(screen);
    }
}
