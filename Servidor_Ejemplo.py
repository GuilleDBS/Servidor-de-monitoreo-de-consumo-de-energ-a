from flask import Flask, request, jsonify, render_template_string

app = Flask(__name__)

# Lista para guardar los últimos datos recibidos
historial = []

# Página principal con gráfico
@app.route('/')
def home():
    html = """
    <!DOCTYPE html>
    <html>
    <head>
        <title>Consumo de Energía</title>
        <script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
    </head>
    <body>
        <h2>Consumo de Energía (kWh)</h2>
        <canvas id="grafico" width="800" height="400"></canvas>

        <script>
            const ctx = document.getElementById('grafico').getContext('2d');
            const data = {
                labels: [], // Horas
                datasets: [{
                    label: 'Consumo (kWh)',
                    data: [],
                    fill: false,
                    borderColor: 'rgb(75, 192, 192)',
                    tension: 0.1
                }]
            };
            const config = {
                type: 'line',
                data: data,
                options: {
                    scales: {
                        x: { title: { display: true, text: 'Hora' } },
                        y: { title: { display: true, text: 'kWh' }, beginAtZero: true }
                    }
                }
            };
            const chart = new Chart(ctx, config);

            async function actualizarDatos() {
                const response = await fetch('/historial');
                const json = await response.json();

                // Limpiar los arrays
                data.labels = [];
                data.datasets[0].data = [];

                json.forEach(item => {
                    const partes = item.split("\\n");
                    const consumo = parseFloat(partes[0]);
                    const hora = partes.length > 1 ? partes[1] : '';
                    data.labels.push(hora);
                    data.datasets[0].data.push(consumo);
                });

                chart.update();
            }

            setInterval(actualizarDatos, 2000); // cada 2s
            actualizarDatos();
        </script>
    </body>
    </html>
    """
    return render_template_string(html)

# Endpoint para recibir datos del ESP32
@app.route('/datos', methods=['POST'])
def recibir_datos():
    data = request.get_json()
    print("Datos recibidos:", data)
    if data is not None and 'consumo' in data:
        historial.append(data['consumo'])
        # Limitar historial a últimos 50 datos
        if len(historial) > 50:
            historial.pop(0)
    return jsonify({"status": "OK", "recibido": data}), 200

# Endpoint para dar historial en JSON
@app.route('/historial', methods=['GET'])
def get_historial():
    return jsonify(historial)

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000)
