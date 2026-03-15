package me.kugel.il2cppstuff;

import androidx.appcompat.app.AppCompatActivity;

import android.os.Bundle;
import android.widget.TextView;

import me.kugel.il2cppstuff.databinding.ActivityMainBinding;

public class MainActivity extends AppCompatActivity {

    // Used to load the 'il2cppstuff' library on application startup.
    static {
        System.loadLibrary("il2cppstuff");
    }

    private ActivityMainBinding binding;

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        super.onCreate(savedInstanceState);

        binding = ActivityMainBinding.inflate(getLayoutInflater());
        setContentView(binding.getRoot());


    }


}