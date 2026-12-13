
package com.gabrieldead.risingandroid;

import android.app.Activity;
import android.os.Bundle;
import android.graphics.Color;
import android.view.Gravity;
import android.widget.TextView;

public class MainActivity extends Activity {

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        TextView screen = new TextView(this);
        screen.setText("DEAD RISING ANDROID\n\nANDROID TEST APK\n\nBUILD SUCCESSFUL");
        screen.setTextColor(Color.WHITE);
        screen.setTextSize(25);
        screen.setGravity(Gravity.CENTER);
        screen.setBackgroundColor(Color.rgb(20, 20, 20));

        setContentView(screen);
    }
}
