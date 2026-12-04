package com.smartwater.monitoring.controllers;

import org.springframework.beans.factory.annotation.Autowired;
import org.springframework.web.bind.annotation.CrossOrigin;
import org.springframework.web.bind.annotation.GetMapping;
import org.springframework.web.bind.annotation.PostMapping;
import org.springframework.web.bind.annotation.RequestBody;
import org.springframework.web.bind.annotation.RequestMapping;
import org.springframework.web.bind.annotation.RestController;

import com.smartwater.monitoring.dtos.SensorDataDto;
import com.smartwater.monitoring.services.SensorDataService;

@RestController
@RequestMapping("/api/sensors")
@CrossOrigin(origins = "*")
public class SensorData {
	
	@Autowired
	private SensorDataService sensorDataService;
	
	@PostMapping("/data")
	public String recieveSensorData(@RequestBody String rawData) {
		
		sensorDataService.processSensorData(rawData);
		
		return "Sensor Data Received Successfully..";
	}
	
	@GetMapping("/latestData")
	public SensorDataDto getLatestSensorData() {
		return sensorDataService.getLatestData();
	}
	
	
}
