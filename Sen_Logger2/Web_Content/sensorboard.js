document.addEventListener("DOMContentLoaded", function() {
    
    // Function to update a specific element by ID
    function setVal(id, value) {
        const el = document.getElementById(id);
        if (el) {
            el.innerText = value;
        }
    }

    async function fetchSensorData() {
        try {
            // Request the data from the STM32
            const response = await fetch('/get_tof_data.json');
            
            if (!response.ok) {
                throw new Error(`HTTP error! status: ${response.status}`);
            }

            // Parse the JSON response
            const data = await response.json();

            // --- Update Environment Section ---
            // Note: data.env matches the C code's "env" key
            setVal('temp-val', data.env.temp);
            setVal('hum-val',  data.env.hum);
            setVal('press-val',data.env.press);

            // --- Update Accelerometer Section ---
            setVal('accel-x', data.motion.accel.x);
            setVal('accel-y', data.motion.accel.y);
            setVal('accel-z', data.motion.accel.z);

            // --- Update Gyroscope Section ---
            setVal('gyro-x', data.motion.gyro.x);
            setVal('gyro-y', data.motion.gyro.y);
            setVal('gyro-z', data.motion.gyro.z);

            // --- Update Magnetometer Section ---
            setVal('mag-x', data.motion.mag.x);
            setVal('mag-y', data.motion.mag.y);
            setVal('mag-z', data.motion.mag.z);

            // --- Update Timestamp ---
            setVal('ts-val', data.ts + " ms");

        } catch (error) {
            console.error("Error fetching data:", error);
            document.getElementById('ts-val').innerText = "Connection Lost";
        }
    }

    // Refresh data every 500 milliseconds (0.5 seconds)
    setInterval(fetchSensorData, 500);
});