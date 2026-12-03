// Escucha el canal privado de ntfy.sh y pasa la orden a la pestana de Discord
let socket = null;
let current = "";
let last = 0;

async function connect() {
  const { code = "" } = await chrome.storage.local.get("code");
  if (socket && current === code && socket.readyState <= WebSocket.OPEN) return;
  if (socket) socket.close();
  socket = null;
  current = code;
  if (!code) return setStatus("Escribe tu codigo");
  const ws = new WebSocket(`wss://ntfy.sh/gdad-${code}/ws`);
  socket = ws;
  ws.onopen = () => setStatus("Conectado, esperando al juego");
  ws.onclose = () => {
    if (socket !== ws) return;
    socket = null;
    setStatus("Desconectado, reintentando");
    setTimeout(connect, 5000);
  };
  ws.onmessage = async (event) => {
    const data = JSON.parse(event.data);
    if (data.event !== "message") return;
    const [command, stamp] = String(data.message).split(":");
    if (command !== "deafen" && command !== "undeafen") return;
    // Un aviso atrasado no debe pisar a uno mas nuevo
    if (Number(stamp) < last) return;
    last = Number(stamp);
    const tabs = await chrome.tabs.query({ url: "https://discord.com/*" });
    if (!tabs.length) return setStatus("No hay ninguna pestana de Discord abierta");
    for (const tab of tabs) {
      try {
        const answer = await chrome.tabs.sendMessage(tab.id, command);
        setStatus(`${command}: ${answer}`);
      } catch {
        setStatus("Recarga la pestana de Discord (F5)");
      }
    }
  };
}

function setStatus(status) {
  chrome.storage.local.set({ status });
}

// El trabajador de la extension se duerme sin actividad: esto lo mantiene despierto
setInterval(() => chrome.runtime.getPlatformInfo(), 20000);
chrome.alarms.create("reconnect", { periodInMinutes: 0.5 });
chrome.alarms.onAlarm.addListener(connect);
chrome.runtime.onStartup.addListener(connect);
chrome.runtime.onInstalled.addListener(connect);
chrome.storage.onChanged.addListener((changes) => { if (changes.code) connect(); });
connect();
