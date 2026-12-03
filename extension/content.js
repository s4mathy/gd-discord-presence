// Pulsa el boton de ensordecer de Discord web
let weDeafened = false;

function findButton() {
  const labels = /^(deafen|undeafen|ensordecer|dejar de ensordecer|desactivar ensordecimiento)$/i;
  return [...document.querySelectorAll("button[aria-label]")]
    .find((b) => labels.test(b.getAttribute("aria-label").trim()));
}

function isDeafened(button) {
  const checked = button.getAttribute("aria-checked");
  if (checked !== null) return checked === "true";
  return !/^(deafen|ensordecer)$/i.test(button.getAttribute("aria-label").trim());
}

function handle(command) {
  const button = findButton();
  if (!button) return "no encontre el boton de ensordecer";
  if (command === "deafen") {
    if (isDeafened(button)) return weDeafened ? "ok" : "ya estabas ensordecido";
    button.click();
    weDeafened = true;
    return "ok";
  }
  // Solo se devuelve el audio si lo quitamos nosotros
  if (!weDeafened) return "nada que hacer";
  weDeafened = false;
  if (isDeafened(button)) button.click();
  return "ok";
}

chrome.runtime.onMessage.addListener((command, sender, reply) => reply(handle(command)));
