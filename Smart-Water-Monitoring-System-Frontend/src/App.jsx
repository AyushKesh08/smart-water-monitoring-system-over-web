import { useEffect, useState } from "react";
import axios from "axios";
import "./App.css";

function App() {
  const [sensorData, setSensorData] = useState({
    ph: 0,
    tds: 0,
    temperature: 0
  });

  const [error, setError] = useState("");

  // Theme management
  const [theme, setTheme] = useState(() => {
    return localStorage.getItem("water-dashboard-theme") || "light";
  });

  useEffect(() => {
    document.documentElement.setAttribute("data-theme", theme);
    localStorage.setItem("water-dashboard-theme", theme);
  }, [theme]);

  const toggleTheme = () => {
    setTheme((prevTheme) =>
      prevTheme === "light" ? "dark" : "light"
    );
  };

  const fetchSensorData = async () => {
    try {
      const response = await axios.get(
        "https://smart-water-monitoring-system-over-web.onrender.com/api/sensors/latestData"
      );

      if (response.data) {
        setSensorData(response.data);
        setError("");
      }
    } catch (err) {
      setError("Unable to connect to server");
      console.error("Error fetching sensor data:", err);
    }
  };

  useEffect(() => {
    fetchSensorData();

    const interval = setInterval(fetchSensorData, 3000);

    return () => clearInterval(interval);
  }, []);

  const isWaterQualityGood =
    sensorData.ph >= 6.5 &&
    sensorData.ph <= 15.5 &&
    sensorData.tds <= 500 &&
    sensorData.temperature >= 0 &&
    sensorData.temperature <= 35;

  return (
    <div className="dashboard">

      <header className="dashboard-header">

        <div className="header-content">
          <h1>Smart Water Monitoring System</h1>
          <p>Real-Time Water Quality Dashboard</p>
        </div>

        <button
          className="theme-toggle"
          onClick={toggleTheme}
          aria-label={`Switch to ${theme === "light" ? "dark" : "light"} mode`}
          title={`Switch to ${theme === "light" ? "dark" : "light"} mode`}
        >
          {theme === "light" ? "🌙 Dark Mode" : "☀️ Light Mode"}
        </button>

      </header>

      {error && <p className="error">{error}</p>}

      <div className="sensor-container">

        <div className="sensor-card">
          <h2>pH Level</h2>
          <h1>{sensorData.ph.toFixed(2)}</h1>
          <p>Current pH Value</p>
        </div>

        <div className="sensor-card">
          <h2>TDS Level</h2>
          <h1>{sensorData.tds.toFixed(2)}</h1>
          <p>ppm</p>
        </div>

        <div className="sensor-card">
          <h2>Temperature</h2>
          <h1>{sensorData.temperature.toFixed(2)} °C</h1>
          <p>Current Temperature</p>
        </div>

      </div>

      <div className="quality-card">
        <h2>Overall Water Quality</h2>

        <h1 className={isWaterQualityGood ? "good" : "bad"}>
          {isWaterQualityGood ? "GOOD" : "NOT GOOD"}
        </h1>

        <p>
          {isWaterQualityGood
            ? "All measured parameters are within the selected ranges."
            : "One or more measured parameters are outside the selected ranges."}
        </p>
      </div>

    </div>
  );
}

export default App;
