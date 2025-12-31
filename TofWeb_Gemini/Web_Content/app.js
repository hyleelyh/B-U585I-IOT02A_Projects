// This function will run once the HTML document is fully loaded
document.addEventListener("DOMContentLoaded", function() {
    
    const gridContainer = document.getElementById('tof-grid');
    const timestampEl = document.getElementById('timestamp');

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
            // This is the key part: we request a special URL from our board.
            // This URL won't point to a file, but to a CGI handler we will write.
            const response = await fetch('/get_tof_data.json');
            if (!response.ok) {
                throw new Error(`HTTP error! status: ${response.status}`);
            }
            const data = await response.json();

            // Update the grid cells with new distance data
            data.distances.forEach((distance, index) => {
                const cell = document.getElementById('cell-' + index);
                if (cell) {
                    cell.innerText = distance;
                    // We will add color mapping logic here later
                    // e.g., cell.style.backgroundColor = mapDistanceToColor(distance);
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
