// This function will run once the HTML document is fully loaded
document.addEventListener("DOMContentLoaded", function() {

    const gridContainer = document.getElementById('tof-grid');
    const timestampEl = document.getElementById('timestamp');

    // --- NEW: Configuration for our color map ---
    const MIN_DISTANCE = 0;    // The lowest distance value we expect (closest)
    const MAX_DISTANCE = 1750; // The highest distance value we expect (farthest)

    /**
     * Maps a distance value to a color on a rainbow scale (Blue to Red).
     * We use the HSL color model, where Hue represents the color on a 360-degree wheel.
     * We will map our distance range to a Hue range from Blue (far/cold) to Red (close/hot).
     * @param {number} distance The distance measurement from the sensor.
     * @param {number} min The minimum distance in our range.
     * @param {number} max The maximum distance in our range.
     * @returns {string} A CSS color string in the format "hsl(hue, 100%, 50%)".
     */
    function mapDistanceToColor(distance, min, max) {
        // Step 1: Clamp the distance to our expected range to avoid weird colors.
        const clampedDistance = Math.max(min, Math.min(distance, max));

        // Step 2: Normalize the value to a 0.0 to 1.0 ratio.
        const ratio = (clampedDistance - min) / (max - min);

        // Step 3: Map the ratio to a Hue value.
        // We want far distances (ratio near 1.0) to be Blue (Hue ~240)
        // and close distances (ratio near 0.0) to be Red (Hue 0).
        // So, we map the ratio [0.0, 1.0] to the hue range [0, 240] but inverted.
        const hue = 240 - (ratio * 240);

        // Step 4: Return the full HSL color string.
        // Saturation is 100% for a vivid color.
        // Lightness is 50% for the purest color shade.
        return `hsl(${hue}, 100%, 50%)`;
    }

    // Create the 64 cells for our grid
    for (let i = 0; i < 64; i++) {
        const cell = document.createElement('div');
        cell.className = 'grid-cell';
        cell.id = 'cell-' + i;
        cell.innerText = '...';
        gridContainer.appendChild(cell);
    }

    // Function to fetch data and update the UI
    async function updateSensorData() {
        try {
            const response = await fetch('/get_tof_data.json');
            if (!response.ok) {
                throw new Error(`HTTP error! status: ${response.status}`);
            }
            const data = await response.json();

            // Update the grid cells with new distance data
            data.distances.forEach((distance, index) => {
                const cell = document.getElementById('cell-' + index);
                if (cell) {
                    // Update the text to show the distance
                    cell.innerText = distance;

                    // --- NEW: Update the background color based on the distance ---
                    cell.style.backgroundColor = mapDistanceToColor(distance, MIN_DISTANCE, MAX_DISTANCE);

                    // --- NEW (Optional Enhancement): Adjust text color for readability ---
                    // On very bright colors like yellow, black text is more readable than white.
                    // We can check the hue to make a smart decision.
                    const ratio = (Math.max(MIN_DISTANCE, Math.min(distance, MAX_DISTANCE)) - MIN_DISTANCE) / (MAX_DISTANCE - MIN_DISTANCE);
                    const hue = 240 - (ratio * 240);
                    // The "brightest" part of our rainbow is yellow/green (Hue ~60-120)
                    if (hue > 50 && hue < 150) {
                        cell.style.color = 'black';
                    } else {
                        cell.style.color = 'white';
                    }
                }
            });

            // Update the timestamp
            timestampEl.innerText = data.timestamp;

        } catch (error) {
            console.error("Could not fetch sensor data:", error);
        }
    }

    // Call the update function every 500 milliseconds
    setInterval(updateSensorData, 500);
});