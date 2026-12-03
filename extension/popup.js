const input = document.getElementById("code");
const status = document.getElementById("status");
chrome.storage.local.get(["code", "status"]).then((v) => {
  input.value = v.code || "";
  status.textContent = v.status || "";
});
document.getElementById("save").onclick = () => {
  const code = input.value.toLowerCase().replace(/[^a-z0-9]/g, "");
  if (code.length !== 16) { status.textContent = "El codigo tiene 16 letras y numeros"; return; }
  chrome.storage.local.set({ code });
};
chrome.storage.onChanged.addListener((c) => { if (c.status) status.textContent = c.status.newValue; });
