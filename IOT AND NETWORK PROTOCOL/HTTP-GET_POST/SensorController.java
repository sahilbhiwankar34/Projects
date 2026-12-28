package com.example.demo;

import java.util.Collections;
import java.util.HashMap;
import java.util.Map;

import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

@RestController
@RequestMapping("/api")
public class SensorController {

    // Stores the latest sensor readings
    private volatile Map<String, Object> latestSensorData =
            Collections.emptyMap();

    @GetMapping("/status")
    public Map<String, Object> getStatus() {
        return latestSensorData;
    }

    @PostMapping("/sensors")
    public String receiveSensorData(
            @RequestBody Map<String, Object> data) {

        // Update the latest sensor readings
        latestSensorData = Collections.unmodifiableMap(
                new HashMap<>(data)
        );

        System.out.println("Received Sensor Data:");
        System.out.println(latestSensorData);

        return "Sensor data received successfully!";
    }
}