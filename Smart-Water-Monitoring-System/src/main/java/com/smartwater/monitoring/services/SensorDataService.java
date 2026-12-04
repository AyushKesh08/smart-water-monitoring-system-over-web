package com.smartwater.monitoring.services;

import org.springframework.stereotype.Service;

import com.smartwater.monitoring.dtos.SensorDataDto;

@Service
public class SensorDataService {

	private SensorDataDto latestData;
	
	public void processSensorData(String rawData) {
		String[] values = rawData.split(",");
		
		if(values.length != 3) {
			throw new IllegalArgumentException("Invalid Sensor Data...");
		}
		
		double ph = Double.parseDouble(values[0].trim());
		double tds = Double.parseDouble(values[1].trim());
		double temperature = Double.parseDouble(values[2].trim());
		
		latestData = new SensorDataDto(ph, tds, temperature);
				
	}
		public SensorDataDto getLatestData() {
			return latestData;
		}
}
