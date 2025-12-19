const FIREBASE_URL = "https://smart-plant-watering-sys-c1e6b-default-rtdb.firebaseio.com/plant.json"; // zamijeni sa svojim URL-om

async function fetchData() {
    try {
        const response = await fetch(FIREBASE_URL);
        const data = await response.json();

        if (data) {
            document.getElementById("temp").textContent = data.temperature ?? "--";
            document.getElementById("hum").textContent = data.humidity ?? "--";
            document.getElementById("soil").textContent = data.soil ?? "--";
            document.getElementById("pump").textContent = data.pump ? "ON 💧" : "OFF ❌";
        }
    } catch (error) {
        console.log("Greška pri dohvaćanju podataka:", error);
    }
}

// Osvježava podatke svake 2 sekunde
setInterval(fetchData, 2000);
fetchData(); // odmah prva provjera
