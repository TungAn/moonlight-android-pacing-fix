package com.limelight;

import android.app.Activity;
import android.app.Application;
import android.content.pm.ActivityInfo;
import android.os.Bundle;
import android.widget.Toast;

import com.limelight.preferences.PreferenceConfiguration;
import com.limelight.profiles.ProfilesManager;

public class ArtemisApplication extends Application {
    @Override
    public void onCreate() {
        super.onCreate();
        ProfilesManager profilesManager = ProfilesManager.getInstance();
        if (!profilesManager.load(this)) {
            Toast.makeText(this, R.string.profile_manager_failed_to_load, Toast.LENGTH_LONG).show();
        }

        registerActivityLifecycleCallbacks(new ActivityLifecycleCallbacks() {
            @Override
            public void onActivityCreated(Activity activity, Bundle savedInstanceState) {
                applyOrientation(activity);
            }

            @Override
            public void onActivityStarted(Activity activity) {
            }

            @Override
            public void onActivityResumed(Activity activity) {
                applyOrientation(activity);
            }

            @Override
            public void onActivityPaused(Activity activity) {
            }

            @Override
            public void onActivityStopped(Activity activity) {
            }

            @Override
            public void onActivitySaveInstanceState(Activity activity, Bundle outState) {
            }

            @Override
            public void onActivityDestroyed(Activity activity) {
            }

            private void applyOrientation(Activity activity) {
                PreferenceConfiguration config = PreferenceConfiguration.readPreferences(activity);
                int requested = ActivityInfo.SCREEN_ORIENTATION_UNSPECIFIED;

                if (config.appOrientation != null && !config.appOrientation.equals("auto")) {
                    switch (config.appOrientation) {
                        case "portrait":
                            requested = ActivityInfo.SCREEN_ORIENTATION_USER_PORTRAIT;
                            break;
                        case "landscape":
                            requested = ActivityInfo.SCREEN_ORIENTATION_LANDSCAPE;
                            break;
                        case "reverse_landscape":
                            requested = ActivityInfo.SCREEN_ORIENTATION_REVERSE_LANDSCAPE;
                            break;
                    }
                } else {
                    // Default behavior for Moonlight was reverseLandscape in the manifest.
                    // To maintain a landscape-first experience while being more flexible,
                    // we can use SENSOR_LANDSCAPE for "auto".
                    requested = ActivityInfo.SCREEN_ORIENTATION_SENSOR_LANDSCAPE;
                }

                if (activity.getRequestedOrientation() != requested) {
                    activity.setRequestedOrientation(requested);
                }
            }
        });
    }
}