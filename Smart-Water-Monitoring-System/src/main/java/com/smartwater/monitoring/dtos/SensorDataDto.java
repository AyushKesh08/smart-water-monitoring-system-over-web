package com.smartwater.monitoring.dtos;

public class SensorDataDto {

	private double ph;
	private double tds;
	private double temperature;
	
	public SensorDataDto() {
		super();
	}

	public SensorDataDto(double ph, double tds, double temperature) {
		super();
		this.ph = ph;
		this.tds = tds;
		this.temperature = temperature;
	}

	public double getPh() {
		return ph;
	}

	public void setPh(double ph) {
		this.ph = ph;
	}

	public double getTds() {
		return tds;
	}

	public void setTds(double tds) {
		this.tds = tds;
	}

	public double getTemperature() {
		return temperature;
	}

	public void setTemperature(double temperature) {
		this.temperature = temperature;
	}

}
