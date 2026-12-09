<!DOCTYPE html>
<html lang="id">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Smart Parking Dashboard</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <link href="https://fonts.googleapis.com/css2?family=Inter:wght@300;400;600;800&display=swap" rel="stylesheet">
    <style>
        body { font-family: 'Inter', sans-serif; }
        .card-shadow { box-shadow: 0 10px 25px -5px rgba(0, 0, 0, 0.1), 0 8px 10px -6px rgba(0, 0, 0, 0.1); }
    </style>
</head>
<body class="bg-slate-50 text-slate-800 min-h-screen">

    <header class="bg-white border-b border-slate-200">
        <div class="max-w-7xl mx-auto px-6 py-5 flex justify-between items-center">
            <h1 class="text-2xl font-extrabold text-blue-700 tracking-tight">SMART PARKING SYSTEM</h1>
            <div class="flex items-center space-x-2 bg-blue-50 px-4 py-1.5 rounded-full border border-blue-100">
                <div class="h-2.5 w-2.5 rounded-full bg-blue-500 animate-pulse"></div>
                <span class="text-xs font-bold text-blue-600 uppercase tracking-widest">System Online</span>
            </div>
        </div>
    </header>

    <main class="max-w-7xl mx-auto px-6 py-10">
        <div class="grid grid-cols-1 md:grid-cols-2 gap-8 mb-12">
            <div id="card-s1" class="bg-white p-8 rounded-3xl card-shadow border border-slate-100 flex flex-col items-center">
                <h3 class="text-sm font-bold text-slate-400 uppercase tracking-widest mb-4">Slot Parking 01</h3>
                <div id="status-s1" class="text-5xl font-extrabold text-slate-800">LOADING...</div>
            </div>
            <div id="card-s2" class="bg-white p-8 rounded-3xl card-shadow border border-slate-100 flex flex-col items-center">
                <h3 class="text-sm font-bold text-slate-400 uppercase tracking-widest mb-4">Slot Parking 02</h3>
                <div id="status-s2" class="text-5xl font-extrabold text-slate-800">LOADING...</div>
            </div>
        </div>

        <div class="bg-white rounded-3xl card-shadow border border-slate-100 p-8">
            <h2 class="text-xl font-bold mb-6 text-slate-700">Recent Gate Activity</h2>
            <div class="overflow-x-auto">
                <table class="w-full text-left">
                    <thead>
                        <tr class="text-slate-400 text-xs uppercase tracking-widest border-b border-slate-100">
                            <th class="pb-4 px-2">Event</th>
                            <th class="pb-4 px-2 text-right">Timestamp</th>
                        </tr>
                    </thead>
                    <tbody id="log-table" class="text-slate-700 font-medium"></tbody>
                </table>
            </div>
        </div>
    </main>

    <script>
        function updateUI(status, slotId) {
            const card = document.getElementById(`card-${slotId}`);
            const text = document.getElementById(`status-${slotId}`);
            
            if (status === 'TERISI') {
                text.innerText = 'OCCUPIED';
                text.className = 'mt-2 text-5xl font-extrabold text-rose-500';
                card.style.borderColor = '#f43f5e';
            } else {
                text.innerText = 'AVAILABLE';
                text.className = 'mt-2 text-5xl font-extrabold text-blue-600';
                card.style.borderColor = '#2563eb';
            }
        }

        async function fetchData() {
            try {
                const res = await fetch('api.php');
                const data = await res.json();
                if(data.slots.S1) updateUI(data.slots.S1, 's1');
                if(data.slots.S2) updateUI(data.slots.S2, 's2');
                
                const logTable = document.getElementById('log-table');
                logTable.innerHTML = data.logs.map(log => `
                    <tr class="border-b border-slate-50 last:border-0">
                        <td class="py-4 px-2 text-blue-600 font-bold">${log.keterangan.replace('_', ' ')}</td>
                        <td class="py-4 px-2 text-right text-slate-400 text-sm">${log.waktu}</td>
                    </tr>
                `).join('');
            } catch (e) { console.log("Gagal memuat data"); }
        }
        setInterval(fetchData, 1000);
        fetchData();
    </script>
</body>
</html>