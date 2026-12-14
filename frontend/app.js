// Replate web interface (vanilla JavaScript).
// All data structures and algorithms run in the C++ server; this file only
// calls the HTTP API and draws the results.

"use strict";

// ------------------------------------------------------------------ icons
const ICONS = {
  leaf: '<path d="M11 20A7 7 0 0 1 9.8 6.1C15.5 5 17 4.5 19 2c1 2 2 4.2 2 8 0 5.5-4.8 10-10 10Z"/><path d="M2 21c0-3 1.9-5.4 5.1-6"/>',
  dashboard: '<rect x="3" y="3" width="7" height="9" rx="1"/><rect x="14" y="3" width="7" height="5" rx="1"/><rect x="14" y="12" width="7" height="9" rx="1"/><rect x="3" y="16" width="7" height="5" rx="1"/>',
  package: '<path d="M16.5 9.4 7.5 4.2"/><path d="M21 16V8a2 2 0 0 0-1-1.7l-7-4a2 2 0 0 0-2 0l-7 4A2 2 0 0 0 3 8v8a2 2 0 0 0 1 1.7l7 4a2 2 0 0 0 2 0l7-4a2 2 0 0 0 1-1.7Z"/><path d="M3.3 7 12 12l8.7-5"/><path d="M12 22V12"/>',
  clipboard: '<rect x="8" y="2" width="8" height="4" rx="1"/><path d="M16 4h2a2 2 0 0 1 2 2v14a2 2 0 0 1-2 2H6a2 2 0 0 1-2-2V6a2 2 0 0 1 2-2h2"/><path d="M9 12h6"/><path d="M9 16h6"/>',
  truck: '<path d="M14 18V6a2 2 0 0 0-2-2H4a2 2 0 0 0-2 2v11a1 1 0 0 0 1 1h2"/><path d="M15 18H9"/><path d="M19 18h2a1 1 0 0 0 1-1v-3.6a1 1 0 0 0-.2-.6l-3.5-4.4A1 1 0 0 0 17.5 8H14"/><circle cx="17" cy="18" r="2"/><circle cx="7" cy="18" r="2"/>',
  network: '<circle cx="5" cy="6" r="2.5"/><circle cx="19" cy="6" r="2.5"/><circle cx="12" cy="18" r="2.5"/><path d="M7.5 6h9"/><path d="m6.3 8.2 4.4 7.6"/><path d="m17.7 8.2-4.4 7.6"/>',
  layers: '<path d="m12 2 9 5-9 5-9-5 9-5Z"/><path d="m3 12 9 5 9-5"/><path d="m3 17 9 5 9-5"/>',
  reset: '<path d="M3 12a9 9 0 1 0 3-6.7L3 8"/><path d="M3 3v5h5"/>',
  undo: '<path d="M9 14 4 9l5-5"/><path d="M4 9h10.5a5.5 5.5 0 0 1 0 11H11"/>',
  menu: '<path d="M4 6h16"/><path d="M4 12h16"/><path d="M4 18h16"/>',
  plus: '<path d="M12 5v14"/><path d="M5 12h14"/>',
  play: '<path d="m7 4 13 8-13 8V4Z"/>',
  store: '<path d="M3 9 4.5 4h15L21 9"/><path d="M3 9h18v2a3 3 0 0 1-6 0 3 3 0 0 1-6 0 3 3 0 0 1-6 0V9Z"/><path d="M5 13v8h14v-8"/><path d="M10 21v-5h4v5"/>',
  clock: '<circle cx="12" cy="12" r="9"/><path d="M12 7v5l3 2"/>',
  route: '<circle cx="6" cy="19" r="2.5"/><circle cx="18" cy="5" r="2.5"/><path d="M8.5 19H17a3.5 3.5 0 0 0 0-7H7a3.5 3.5 0 0 1 0-7h8.5"/>',
  heart: '<path d="M19 14c1.5-1.5 3-3.2 3-5.5A5.5 5.5 0 0 0 16.5 3c-1.8 0-3 .5-4.5 2-1.5-1.5-2.7-2-4.5-2A5.5 5.5 0 0 0 2 8.5c0 2.3 1.5 4 3 5.5l7 7Z"/>',
  search: '<circle cx="11" cy="11" r="7"/><path d="m20 20-3.5-3.5"/>',
  trash: '<path d="M3 6h18"/><path d="M19 6v14a2 2 0 0 1-2 2H7a2 2 0 0 1-2-2V6"/><path d="M8 6V4a2 2 0 0 1 2-2h4a2 2 0 0 1 2 2v2"/>',
  edit: '<path d="M12 20h9"/><path d="M16.5 3.5a2.1 2.1 0 0 1 3 3L7 19l-4 1 1-4Z"/>',
  x: '<path d="M18 6 6 18"/><path d="m6 6 12 12"/>',
  alert: '<path d="m21.7 18-8-14a2 2 0 0 0-3.4 0l-8 14A2 2 0 0 0 4 21h16a2 2 0 0 0 1.7-3Z"/><path d="M12 9v4"/><path d="M12 17h.01"/>',
  check: '<path d="M20 6 9 17l-5-5"/>',
  checkCircle: '<circle cx="12" cy="12" r="9"/><path d="m8.5 12 2.5 2.5 4.5-5"/>',
  info: '<circle cx="12" cy="12" r="9"/><path d="M12 16v-4"/><path d="M12 8h.01"/>',
  pin: '<path d="M20 10c0 6-8 12-8 12s-8-6-8-12a8 8 0 0 1 16 0Z"/><circle cx="12" cy="10" r="3"/>',
  user: '<circle cx="12" cy="8" r="4"/><path d="M4 21a8 8 0 0 1 16 0"/>',
  snow: '<path d="M12 2v20"/><path d="m4.9 7 14.2 10"/><path d="m4.9 17 14.2-10"/><path d="m9 4 3 2 3-2"/><path d="m9 20 3-2 3 2"/>',
  box: '<rect x="3" y="7" width="18" height="13" rx="1"/><path d="M3 7l2-4h14l2 4"/><path d="M10 11h4"/>',
  inbox: '<path d="M22 12h-6l-2 3h-4l-2-3H2"/><path d="M5.5 5.1 2 12v6a2 2 0 0 0 2 2h16a2 2 0 0 0 2-2v-6l-3.5-6.9A2 2 0 0 0 16.8 4H7.2a2 2 0 0 0-1.7 1.1Z"/>',
  hourglass: '<path d="M5 22h14"/><path d="M5 2h14"/><path d="M17 22v-4.2a2 2 0 0 0-.6-1.4L12 12l-4.4 4.4a2 2 0 0 0-.6 1.4V22"/><path d="M7 2v4.2a2 2 0 0 0 .6 1.4L12 12l4.4-4.4a2 2 0 0 0 .6-1.4V2"/>',
  ban: '<circle cx="12" cy="12" r="9"/><path d="m5.7 5.7 12.6 12.6"/>',
  meal: '<path d="M3 11h18a9 9 0 0 1-18 0Z"/><path d="M8 7c0-1.5 1-1.5 1-3"/><path d="M12 7c0-1.5 1-1.5 1-3"/><path d="M16 7c0-1.5 1-1.5 1-3"/>',
  bread: '<path d="M5 11a4 4 0 0 1 2-7.5h10A4 4 0 0 1 19 11v8a1 1 0 0 1-1 1H6a1 1 0 0 1-1-1Z"/><path d="M9 11v5"/><path d="M15 11v5"/>',
  apple: '<path d="M12 7c-2-1.5-7-1.5-7 4.5C5 16 8 21 10 21c1 0 1.3-.5 2-.5s1 .5 2 .5c2 0 5-5 5-9.5C19 5.5 14 5.5 12 7Z"/><path d="M12 7c0-2 1-4 3-4"/>',
  milk: '<path d="M8 2h8"/><path d="M9 2v3l-3 4v12a1 1 0 0 0 1 1h10a1 1 0 0 0 1-1V9l-3-4V2"/><path d="M6 13h12"/>',
  swap: '<path d="m16 3 4 4-4 4"/><path d="M20 7H4"/><path d="m8 21-4-4 4-4"/><path d="M4 17h16"/>'
};

function icon(name) {
  return '<svg class="icon" viewBox="0 0 24 24" aria-hidden="true">' + (ICONS[name] || "") + "</svg>";
}

function fillIcons(root) {
  root.querySelectorAll("[data-icon]").forEach(function (el) {
    el.innerHTML = icon(el.getAttribute("data-icon"));
    el.removeAttribute("data-icon");
  });
}

// ------------------------------------------------------------------ constants
const CATEGORIES = ["Hazır Yemek", "Unlu Mamul", "Meyve-Sebze", "Süt Ürünleri", "Paketli Gıda"];
// Each category is shown with a neutral colour tile and icon instead of a photo,
// so a card never shows a food that does not match its name.
const CATEGORY_TILES = {
  "Hazır Yemek": { icon: "meal", color: "#B45309", soft: "#FEF3C7" },
  "Unlu Mamul": { icon: "bread", color: "#92400E", soft: "#FDE8D0" },
  "Meyve-Sebze": { icon: "apple", color: "#4D7C0F", soft: "#E8F3D6" },
  "Süt Ürünleri": { icon: "milk", color: "#1D4ED8", soft: "#DBEAFE" },
  "Paketli Gıda": { icon: "box", color: "#6D28D9", soft: "#EDE9FE" }
};
const DONATION_STATUS = {
  Available: ["Dağıtıma Hazır", "green"],
  Partial: ["Kısmen Dağıtıldı", "blue"],
  Distributed: ["Tamamen Dağıtıldı", "gray"],
  Expired: ["Süresi Doldu", "red"]
};
const REQUEST_STATUS = {
  Pending: ["Sırada Bekliyor", "amber"],
  Partial: ["Kısmen Karşılandı", "blue"],
  Completed: ["Tamamı Atandı", "green"],
  Cancelled: ["İptal Edildi", "gray"]
};
const DISTRIBUTION_STATUS = {
  Assigned: ["Teslimat Bekleniyor", "blue"],
  Delivered: ["Teslim Edildi", "green"],
  Expired: ["Süresi Geçti", "red"]
};
const LOCATION_TYPES = {
  restaurant: { label: "Restoran", color: "#098D2E", letter: "R" },
  store: { label: "Market", color: "#0D9488", letter: "M" },
  bakery: { label: "Fırın", color: "#D97706", letter: "F" },
  charity: { label: "Dernek", color: "#2563EB", letter: "D" },
  foodbank: { label: "Gıda Bankası", color: "#7C3AED", letter: "G" },
  individual: { label: "Bireysel", color: "#DB2777", letter: "B" },
  intersection: { label: "Kavşak", color: "#6B7280", letter: "" }
};
// Donation forms use donor places, request forms use receiver places.
const DONOR_TYPES = ["restaurant", "store", "bakery"];
const RECEIVER_TYPES = ["charity", "foodbank", "individual"];

// Every panel page: [hash part, tab label, section id, subtitle].
const ROLES = {
  bagisci: {
    label: "Bağışçı Paneli", identityTypes: DONOR_TYPES,
    pages: [
      ["anasayfa", "Ana Sayfa", "donor-home", "Bağışlarınızın kısa özeti"],
      ["ekle", "Bağış Ekle", "donor-add", "Fazla gıdanızı birkaç adımda kaydedin"],
      ["bagislarim", "Bağışlarım", "donor-donations", "Kaydettiğiniz tüm bağışlar"],
      ["talepler", "Gelen Talepler", "donor-requests", "Bağışlarınız için gelen talepler"],
      ["dagitimlarim", "Dağıtımlarım", "donor-distributions", "Bağışlarınızın kime ve hangi rotayla gittiği"]
    ]
  },
  talep: {
    label: "Talep Sahibi Paneli", identityTypes: RECEIVER_TYPES,
    pages: [
      ["gidalar", "Mevcut Gıdalar", "recv-foods", "Bağışçıların şu anda paylaştığı gıdalar"],
      ["taleplerim", "Taleplerim", "recv-requests", "Talep ettiğiniz gıdalar ve durumları"],
      ["teslimatlarim", "Teslimatlarım", "recv-deliveries", "Size gönderilen gıdalar"]
    ]
  },
  veri: {
    label: "Veri Yapıları", identityTypes: null,
    pages: [
      ["yapilar", "Veri Yapıları", "lab-structures", "Sunucudaki veri yapılarının gerçek, anlık içeriği"],
      ["ag", "Ulaşım Ağı", "lab-network", "Graf, komşuluk matrisi ve Dijkstra en kısa yol testi"],
      ["dagitim", "Sistem Geneli Dağıtım", "lab-distribution", "Tüm bağışçılar için tek seferde dağıtım"]
    ]
  }
};

// ------------------------------------------------------------------ state
const state = {
  role: null,
  page: null,
  identity: { bagisci: readSavedIdentity("bagisci"), talep: readSavedIdentity("talep") },
  editingId: null,
  locations: [],
  edges: [],
  matrix: [],
  donations: [],
  found: [],
  canUndo: false,
  undoLocation: -1,
  queue: [],
  history: [],
  distributions: [],
  stats: null,
  structures: null,
  lastResults: null,
  donorResults: null,
  routeRecord: null,
  lostRequests: [],
  routeStart: null,
  routeEnd: null,
  routePath: [],
  selectedEdge: null
};

function readSavedIdentity(role) {
  const value = localStorage.getItem("replate." + role);
  return value === null ? null : Number(value);
}

// ------------------------------------------------------------------ helpers
const $ = function (id) { return document.getElementById(id); };

function escapeHtml(value) {
  return String(value === null || value === undefined ? "" : value)
    .replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
    .replace(/"/g, "&quot;").replace(/'/g, "&#39;");
}

function badge(map, status) {
  const entry = map[status] || [status, "gray"];
  return '<span class="badge ' + entry[1] + '">' + escapeHtml(entry[0]) + "</span>";
}

function formatDistance(meters) {
  if (meters < 1000) return meters + " m";
  return (meters / 1000).toFixed(1).replace(".", ",") + " km";
}

function formatMinutesLeft(minutes) {
  if (minutes <= 0) return "Süresi doldu";
  if (minutes < 60) return minutes + " dk kaldı";
  const hours = Math.floor(minutes / 60);
  if (hours < 48) return hours + " sa " + (minutes % 60) + " dk kaldı";
  return Math.floor(hours / 24) + " gün kaldı";
}

function formatDateTime(text) {
  // "2026-12-08 14:30" -> "08.12.2026 14:30"
  if (!text || text.length < 16) return text || "";
  return text.substr(8, 2) + "." + text.substr(5, 2) + "." + text.substr(0, 4) + " " + text.substr(11, 5);
}

// Location ids come from the C++ graph and may have gaps, so look them up by id.
function findLocation(id) {
  return state.locations.find(function (l) { return l.id === id; });
}

function locationName(id) {
  const loc = findLocation(id);
  return loc ? loc.name : "?";
}

function categoryTile(category, css, extra) {
  const t = CATEGORY_TILES[category] || { icon: "box", color: "#6B7280", soft: "#F3F4F6" };
  return '<div class="tile ' + css + '" style="background:' + t.soft + ";color:" + t.color + '">' + icon(t.icon) + (extra || "") + "</div>";
}

function routeNames(route) {
  if (!route) return "";
  return route.split("-").map(function (id) { return locationName(Number(id)); }).join(" → ");
}

function toLocalInputValue(date) {
  const pad = function (n) { return String(n).padStart(2, "0"); };
  return date.getFullYear() + "-" + pad(date.getMonth() + 1) + "-" + pad(date.getDate()) +
    "T" + pad(date.getHours()) + ":" + pad(date.getMinutes());
}

function emptyBox(iconName, text) {
  return '<div class="empty">' + icon(iconName) + escapeHtml(text) + "</div>";
}

function toast(message, type) {
  const box = document.createElement("div");
  box.className = "toast " + (type || "success");
  box.innerHTML = icon(type === "error" || type === "warn" ? "alert" : "checkCircle") + "<span>" + escapeHtml(message) + "</span>";
  $("toasts").appendChild(box);
  setTimeout(function () { box.remove(); }, type === "error" || type === "warn" ? 7000 : 3500);
}

// Every API call goes through here. Errors from C++ arrive as {ok:false, error:"..."}.
async function api(path, body) {
  const options = body === undefined ? {} : {
    method: "POST",
    headers: { "Content-Type": "application/json" },
    body: JSON.stringify(body)
  };
  let response;
  try {
    response = await fetch(path, options);
  } catch (e) {
    throw new Error("Sunucuya ulaşılamadı. replate.exe çalışıyor mu?");
  }
  let data;
  try {
    data = await response.json();
  } catch (e) {
    throw new Error("Sunucudan geçersiz yanıt alındı.");
  }
  if (!data.ok) throw new Error(data.error || "Bilinmeyen hata.");
  return data;
}

async function run(action, successMessage) {
  try {
    const result = await action();
    if (successMessage) toast(typeof successMessage === "function" ? successMessage(result) : successMessage);
    await refresh();
    return result;
  } catch (e) {
    toast(e.message, "error");
    await refresh().catch(function () {});
    return null;
  }
}

function confirmDialog(title, text, okLabel) {
  return new Promise(function (resolve) {
    $("confirmTitle").textContent = title;
    $("confirmText").textContent = text;
    $("confirmOk").textContent = okLabel || "Onayla";
    $("confirmModal").classList.remove("hidden");
    function close(answer) {
      $("confirmModal").classList.add("hidden");
      $("confirmOk").onclick = null;
      $("confirmCancel").onclick = null;
      resolve(answer);
    }
    $("confirmOk").onclick = function () { close(true); };
    $("confirmCancel").onclick = function () { close(false); };
    $("confirmOk").focus();
  });
}

// ------------------------------------------------------------------ data loading
// Both panels and the academic section read the same C++ data; every page change reloads it.
async function refresh() {
  const results = await Promise.all([
    api("/api/graph"), api("/api/donations"), api("/api/requests"),
    api("/api/distributions"), api("/api/statistics"), api("/api/structures"),
    api("/api/donations/search", searchFilters())
  ]);
  const oldIds = state.locations.map(function (l) { return l.id + l.name; }).join(",");
  const newIds = results[0].locations.map(function (l) { return l.id + l.name; }).join(",");
  state.locations = results[0].locations;
  state.edges = results[0].edges;
  state.matrix = results[0].matrix;
  state.noEdge = results[0].noEdge;
  state.donations = results[1].donations;
  state.canUndo = results[1].canUndo;
  state.undoLocation = results[1].undoLocation;
  state.queue = results[2].queue;
  state.history = results[2].history;
  state.distributions = results[3].distributions;
  state.stats = results[4];
  state.structures = results[5];
  state.found = results[6].donations;
  if (oldIds !== newIds) {
    fillLocationSelects();
    fillIdentitySelect();
  }
  renderPage();
}

function fillLocationSelects() {
  document.querySelectorAll(".location-select").forEach(function (select) {
    const previous = select.value;
    select.innerHTML = state.locations.map(function (l) {
      return '<option value="' + l.id + '">' + escapeHtml(l.name) + " (" + LOCATION_TYPES[l.type].label + ")</option>";
    }).join("");
    if (state.locations.some(function (l) { return String(l.id) === previous; })) select.value = previous;
  });
  [["routeFrom", "routeTo"], ["edgeFrom", "edgeTo"]].forEach(function (pair) {
    const second = $(pair[1]);
    if (second.value === $(pair[0]).value && second.options.length > 1) second.selectedIndex = 1;
  });
}

// ------------------------------------------------------------------ demo identity
// A demo identity is simply one donor or receiver place of the graph; nothing is secret.
function identityList(role) {
  const types = ROLES[role].identityTypes;
  if (!types) return [];
  return state.locations.filter(function (l) { return types.indexOf(l.type) >= 0; });
}

function currentIdentity(role) {
  const list = identityList(role);
  let place = list.find(function (l) { return l.id === state.identity[role]; });
  if (!place && list.length > 0) {
    place = list[0];
    state.identity[role] = place.id;
  }
  return place || null;
}

function me() {
  return currentIdentity(state.role);
}

function fillIdentitySelect() {
  if (!state.role || !ROLES[state.role].identityTypes) return;
  const place = me();
  $("identitySelect").innerHTML = identityList(state.role).map(function (l) {
    return '<option value="' + l.id + '">' + escapeHtml(l.name) + " · " + LOCATION_TYPES[l.type].label + "</option>";
  }).join("");
  if (place) $("identitySelect").value = place.id;
}

function changeIdentity() {
  const id = Number($("identitySelect").value);
  state.identity[state.role] = id;
  localStorage.setItem("replate." + state.role, id);
  state.donorResults = null;
  renderPage();
  toast(locationName(id) + " olarak devam ediyorsunuz.");
}

function receiverTypeName(type) {
  return type === "foodbank" ? "Gıda Bankası" : type === "individual" ? "Bireysel" : "Dernek";
}

// ------------------------------------------------------------------ routing
function currentRoute() {
  const parts = location.hash.replace("#", "").split("/");
  if (!ROLES[parts[0]]) return null;
  const pages = ROLES[parts[0]].pages;
  const page = pages.find(function (p) { return p[0] === parts[1]; }) || pages[0];
  return { role: parts[0], page: page };
}

function showPage() {
  if (location.hash === "#bagisci/ekle") {
    history.replaceState(null, "", "#bagisci/anasayfa");
    state.openAddDialog = true;
  }
  const route = currentRoute();
  $("entry").classList.toggle("hidden", route !== null);
  $("shell").classList.toggle("hidden", route === null);
  state.role = route ? route.role : null;
  state.page = route ? route.page[2] : null;
  if (route) {
    const role = ROLES[route.role];
    $("roleLabel").textContent = role.label;
    $("roleLabel").className = "role-pill " + route.role;
    $("tabs").innerHTML = role.pages.map(function (p) {
      return '<a href="#' + route.role + "/" + p[0] + '"' + (p === route.page ? ' class="active"' : "") + ">" + p[1] + "</a>";
    }).join("");
    $("identityBox").classList.toggle("hidden", !role.identityTypes);
    $("resetButton").classList.toggle("hidden", role.identityTypes !== null);
    document.querySelectorAll(".page").forEach(function (p) { p.classList.toggle("active", p.id === "page-" + state.page); });
    $("pageTitle").textContent = route.page[1];
    $("pageSubtitle").textContent = route.page[3];
    fillIdentitySelect();
  }
  window.scrollTo(0, 0);
  renderPage();
  refresh().catch(function (e) { toast(e.message, "error"); });
}

function renderPage() {
  if (state.stats === null) return;
  if (state.role === null) { renderEntry(); return; }
  const pages = {
    "donor-home": renderDonorHome,
    "donor-donations": renderDonations,
    "donor-requests": renderOpenRequests,
    "donor-distributions": renderDonorDistributions,
    "recv-foods": renderAvailableFoods,
    "recv-requests": renderMyRequests,
    "recv-deliveries": renderMyDeliveries,
    "lab-structures": renderStructures,
    "lab-network": renderNetwork,
    "lab-distribution": renderDistribution
  };
  const noIdentity = me() === null && ROLES[state.role].identityTypes !== null;
  $("noDataNote").classList.toggle("hidden", !noIdentity);
  $("noDataText").textContent = state.stats.notice || "Bu panel için kayıtlı kurum yok.";
  if (state.openAddDialog) {
    state.openAddDialog = false;
    openDonationDialog(null);
  }
  if (noIdentity) return;
  pages[state.page]();
}

function renderEntry() {
  const donor = currentIdentity("bagisci");
  const receiver = currentIdentity("talep");
  $("entryDonor").textContent = donor ? "Son seçilen: " + donor.name : "";
  $("entryReceiver").textContent = receiver ? "Son seçilen: " + receiver.name : "";
  $("entryNotice").classList.toggle("hidden", !state.stats.notice);
  $("entryNoticeText").textContent = state.stats.notice || "";
}

function statCards(cards) {
  return cards.map(function (c) {
    return '<div class="stat"><div class="stat-icon ' + c[1] + '">' + icon(c[0]) + "</div><div>" +
      '<div class="stat-value">' + c[2] + '</div><div class="stat-label">' + c[3] + "</div></div></div>";
  }).join("");
}

function sumQuantity(list) {
  return list.reduce(function (sum, x) { return sum + x.quantity; }, 0);
}

function withStatus(list, status) {
  return list.filter(function (x) { return x.status === status; });
}

// ------------------------------------------------------------------ donor panel
function myDonations() {
  const place = me();
  return state.donations.filter(function (d) { return d.locationId === place.id; });
}

function myDonorDistributions() {
  const mine = {};
  myDonations().forEach(function (d) { mine[d.id] = true; });
  return state.distributions.filter(function (x) { return mine[x.donationId]; });
}

function renderDonorHome() {
  const donations = myDonations();
  const active = donations.filter(function (d) { return d.status === "Available" || d.status === "Partial"; });
  const dists = myDonorDistributions();
  const open = incomingRequests().filter(isOpen);
  $("donorStats").innerHTML = statCards([
    ["package", "", sumQuantity(active), "porsiyon dağıtıma hazır"],
    ["inbox", "amber", open.length, "talep dağıtım bekliyor"],
    ["truck", "blue", sumQuantity(withStatus(dists, "Assigned")), "porsiyon teslimat bekliyor"]
  ]);
  const ids = {};
  active.forEach(function (d) { ids[d.id] = d; });
  const upcoming = state.structures.priorityQueue.filter(function (n) { return ids[n.donationId]; });
  $("donorUpcoming").innerHTML = upcoming.length === 0
    ? emptyBox("package", "Dağıtılmayı bekleyen bağışınız yok. Bağış Ekle ile yeni bir bağış kaydedebilirsiniz.")
    : '<div class="row-list">' + upcoming.map(function (n) {
      const d = ids[n.donationId];
      return '<div class="row-item">' + categoryTile(d.category, "row-thumb") +
        '<div class="grow"><div class="title">' + escapeHtml(d.foodName) + '</div><div class="muted small">' +
        d.quantity + " porsiyon" + (d.reserved > 0 ? " · " + d.reserved + " porsiyon talep edildi" : "") + "</div></div>" + timeBadge(d.minutesLeft) + "</div>";
    }).join("") + "</div>";
  const recent = dists.slice(0, 5);
  $("donorRecent").innerHTML = recent.length === 0
    ? emptyBox("truck", "Henüz dağıtılmış bağışınız yok.")
    : '<div class="row-list">' + recent.map(function (x) {
      return '<div class="row-item"><div class="grow"><div class="title">' + escapeHtml(x.foodName) + " → " +
        escapeHtml(x.beneficiaryName) + '</div><div class="muted small">' + x.quantity + " porsiyon · " +
        formatDistance(x.distance) + "</div></div>" + badge(DISTRIBUTION_STATUS, x.status) + "</div>";
    }).join("") + "</div>";
}

function timeBadge(minutes) {
  return '<span class="badge ' + (minutes < 60 ? "red" : minutes < 180 ? "amber" : "gray") + '">' +
    icon("clock") + formatMinutesLeft(minutes) + "</span>";
}

function renderDonationIdentity(place) {
  $("donationIdentity").classList.toggle("hidden", !place);
  if (!place) return;
  $("donationIdentity").innerHTML = icon("store") + "<span>Bağışçı: <strong>" + escapeHtml(place.name) + "</strong> · " +
    LOCATION_TYPES[place.type].label + " · Bağış bu konumdan alınacak</span>";
}

// The add/edit form is a dialog. It is filled once when it opens; the 60-second refresh
// is skipped while a dialog is open, so typing is never erased.
function openDonationDialog(id) {
  const place = me();
  state.editingId = id;
  const form = $("donationForm");
  const donation = state.donations.find(function (d) { return d.id === state.editingId; });
  form.reset();
  renderDonationIdentity(place);
  if (donation) {
    $("donationFormTitle").textContent = "Bağışı Düzenle: " + donation.foodName;
    form.foodName.value = donation.foodName;
    form.category.value = donation.category;
    form.quantity.value = donation.quantity;
    form.storage.value = donation.storage;
    form.deadline.value = donation.deadline.replace(" ", "T");
  } else {
    state.editingId = null;
    $("donationFormTitle").textContent = "Yeni Bağış";
    form.quantity.value = 10;
    form.deadline.value = toLocalInputValue(new Date(Date.now() + 4 * 3600 * 1000));
  }
  form.deadline.min = toLocalInputValue(new Date());
  $("donationModal").classList.remove("hidden");
  form.foodName.focus();
}

function closeDialogs() {
  $("donationModal").classList.add("hidden");
  $("requestModal").classList.add("hidden");
  state.editingId = null;
}

async function submitDonation(event) {
  event.preventDefault();
  const form = $("donationForm");
  const place = me();
  const body = {
    donorName: place ? place.name : "",
    foodName: form.foodName.value.trim(),
    category: form.category.value,
    quantity: Number(form.quantity.value),
    locationId: place ? place.id : -1,
    storage: form.storage.value,
    deadline: form.deadline.value
  };
  const editing = state.editingId !== null;
  if (editing) body.id = state.editingId;
  const button = $("donationSubmit");
  button.disabled = true;
  const result = await run(function () {
    return api(editing ? "/api/donations/edit" : "/api/donations/add", body);
  }, editing ? "Bağış güncellendi." : "Bağış kaydedildi.");
  button.disabled = false;
  if (result) {
    warnIfNotUndoable(result);
    closeDialogs();
    location.hash = "#bagisci/bagislarim";
  }
}

// The C++ undo history has a fixed size; when it is full the action is saved but cannot be undone.
function warnIfNotUndoable(result) {
  if (result.undoSaved === false) {
    toast("Geri alma geçmişi dolu olduğu için bu işlem geri alınamayacak.", "warn");
  }
}

// Searching runs in C++ (LinkedList::search); the panel then keeps only this donor's donations.
function searchFilters() {
  return { text: $("donationSearch").value.trim(), category: "", status: $("statusFilter").value };
}

let searchCounter = 0;
async function searchDonations() {
  const id = ++searchCounter;
  try {
    const r = await api("/api/donations/search", searchFilters());
    if (id !== searchCounter) return;
    state.found = r.donations;
    renderDonations();
  } catch (e) {
    toast(e.message, "error");
  }
}

function renderDonations() {
  const place = me();
  const list = state.found.filter(function (d) { return d.locationId === place.id; });
  const total = myDonations().length;
  $("undoButton").disabled = !state.canUndo || state.undoLocation !== place.id;
  $("donationNote").textContent = total + " bağışınız var" + (list.length !== total ? "; " + list.length + " tanesi gösteriliyor." : ".");
  $("donationGrid").innerHTML = list.length === 0
    ? emptyBox("package", total === 0 ? "Henüz bağış eklemediniz." : "Aramanıza uygun bağış bulunamadı.")
    : list.map(donationCard).join("");
}

function donationCard(d) {
  const used = d.initialQuantity - d.quantity;
  const percent = d.initialQuantity > 0 ? Math.round((used / d.initialQuantity) * 100) : 0;
  const editable = d.status === "Available" && !d.hasDistributions && d.reserved === 0;
  const deletable = !d.hasDistributions && d.reserved === 0;
  const active = d.status === "Available" || d.status === "Partial";
  return '<article class="donation-card' + (active ? "" : " faded") + '">' +
    categoryTile(d.category, "donation-img", badge(DONATION_STATUS, d.status)) +
    '<div class="donation-body"><h4>' + escapeHtml(d.foodName) + "</h4>" +
    '<div class="donation-meta">' +
    icon("box") + "<span>" + escapeHtml(d.category) + " · " + (d.storage === "Soğuk" ? "Soğuk saklama" : "Normal saklama") + "</span>" +
    icon("clock") + "<span>Son tüketim: " + formatDateTime(d.deadline) + "</span>" +
    "</div>" +
    '<div class="small"><strong>' + d.quantity + "</strong> / " + d.initialQuantity + " porsiyon kaldı" +
    (used > 0 ? " · " + used + " dağıtıldı" : "") + "</div>" +
    '<div class="progress"><div style="width:' + percent + '%"></div></div>' +
    (d.reserved > 0 ? '<div class="small"><strong>' + d.reserved + "</strong> porsiyon için bekleyen talep var</div>" : "") +
    "<div>" + (active ? timeBadge(d.minutesLeft) : "") + "</div>" +
    "</div>" +
    '<div class="donation-foot"><span class="grow">' +
    (d.hasDistributions ? "Dağıtıldığı için değiştirilemez" : d.status === "Expired" ? "Süresi doldu, dağıtılmayacak" :
      d.reserved > 0 ? "Bekleyen talep var, değiştirilemez" : "Düzenlenebilir") + "</span>" +
    '<button class="icon-btn" title="Düzenle" data-edit="' + d.id + '"' + (editable ? "" : " disabled") + ">" + icon("edit") + "</button>" +
    '<button class="icon-btn danger" title="Sil" data-delete="' + d.id + '"' + (deletable ? "" : " disabled") + ">" + icon("trash") + "</button>" +
    "</div></article>";
}

function editDonation(id) {
  openDonationDialog(id);
}

async function deleteDonation(id) {
  const d = state.donations.find(function (x) { return x.id === id; });
  if (!d) return;
  const ok = await confirmDialog("Bağış silinsin mi?", d.foodName +
    " silinecek. Gerekirse Bağışlarım sayfasındaki 'Son İşlemi Geri Al' düğmesiyle geri getirebilirsiniz.", "Sil");
  if (!ok) return;
  const result = await run(function () { return api("/api/donations/delete", { id: id }); }, "Bağış silindi.");
  if (result) warnIfNotUndoable(result);
}

function undoDonation() {
  run(function () { return api("/api/undo", { locationId: me().id }); }, function (r) { return "Geri alındı: " + r.undone; });
}

// Individual people are not named to donors; organisations are.
function publicName(r) {
  return r.beneficiaryType === "Bireysel" ? "Bireysel ihtiyaç sahibi" : r.beneficiaryName;
}

function allRequests() {
  return state.queue.concat(state.history);
}

// Requests that target one of this donor's donations (the C++ server sends donorLocationId).
function incomingRequests() {
  const place = me();
  const open = state.queue.filter(function (r) { return r.donorLocationId === place.id; });
  const closed = state.history.filter(function (r) { return r.donorLocationId === place.id; })
    .sort(function (a, b) { return b.id - a.id; });
  return open.concat(closed);
}

function renderOpenRequests() {
  const list = incomingRequests();
  const open = list.filter(isOpen);
  $("openRequestCount").textContent = open.length;
  $("openRequestTable").innerHTML = list.length === 0
    ? '<tr><td colspan="6">' + emptyBox("inbox", "Bağışlarınız için henüz talep gelmedi.") + "</td></tr>"
    : list.map(function (r) {
      return "<tr" + (isOpen(r) ? "" : ' class="closed-row"') + ">" +
        "<td><strong>" + escapeHtml(r.foodName) + '</strong><div class="muted small">' + escapeHtml(r.category) + "</div></td>" +
        '<td class="num"><strong>' + r.requestedQuantity + "</strong> porsiyon</td>" +
        "<td>" + escapeHtml(publicName(r)) + '<div class="muted small">' + escapeHtml(r.beneficiaryType) +
        (r.hasRefrigeration ? " · Buzdolabı var" : "") + "</div></td>" +
        "<td>" + formatDateTime(r.createdAt) + "</td>" +
        "<td>" + (isOpen(r) ? '<span class="position">' + r.queuePosition + "</span>" : "") + "</td>" +
        "<td>" + statusBadge(requestStatus(r)) + "</td></tr>";
    }).join("");
}

function renderDonorDistributions() {
  const open = incomingRequests().filter(isOpen);
  const portions = open.reduce(function (sum, r) { return sum + r.remainingQuantity; }, 0);
  $("donorDistInfo").textContent = open.length === 0
    ? "Bağışlarınız için bekleyen talep yok. Talep geldiğinde Gelen Talepler sayfasında görünür."
    : open.length + " bekleyen talep (" + portions + " porsiyon) var. Sistem, son tüketim zamanı en yakın bağışınızdan başlar, " +
      "talepleri geliş sırasına göre değerlendirir ve her teslimat için en kısa rotayı hesaplar.";
  $("donorDistributeButton").disabled = open.length === 0;

  const result = state.donorResults;
  $("donorResultCard").classList.toggle("hidden", !result);
  if (result) {
    const matched = result.results.filter(function (r) { return r.success; });
    $("donorResultSummary").textContent = matched.length + " teslimat · " + sumQuantity(matched) + " porsiyon";
    $("donorResultList").innerHTML = result.results.length === 0
      ? "<li>" + icon("info") + '<div class="grow">Dağıtılacak bağış bulunamadı.</div></li>'
      : result.results.map(resultItem).join("");
  }

  const dists = myDonorDistributions();
  if (state.routeRecord !== null && !dists.some(function (x) { return x.id === state.routeRecord; })) state.routeRecord = null;
  $("donorDistTable").innerHTML = dists.length === 0
    ? '<tr><td colspan="7">' + emptyBox("truck", "Henüz dağıtım kaydınız yok.") + "</td></tr>"
    : dists.map(function (x) {
      return "<tr" + (x.id === state.routeRecord ? ' class="selected-row"' : "") + "><td><strong>" + escapeHtml(x.foodName) +
        '</strong><div class="muted small">' + formatDateTime(x.createdAt) +
        "</div></td><td>" + escapeHtml(x.beneficiaryName) + '</td><td class="num">' + x.quantity + '</td><td class="num">' +
        formatDistance(x.distance) + '</td><td class="route-text">' + escapeHtml(routeNames(x.route)) + "</td><td>" +
        badge(DISTRIBUTION_STATUS, x.status) + '</td><td><button class="btn btn-secondary btn-sm" data-route="' + x.id + '">' +
        icon("route") + "Rota</button></td></tr>";
    }).join("");
  renderRouteMap(dists.find(function (x) { return x.id === state.routeRecord; }));
}

// Draws the route the C++ Dijkstra stored for one distribution record.
function renderRouteMap(record) {
  $("routeCard").classList.toggle("hidden", !record);
  if (!record) return;
  const path = record.route.split("-").map(Number);
  $("routeTitle").textContent = record.foodName + " → " + record.beneficiaryName;
  $("routeSummary").textContent = formatDistance(record.distance) + " · " + (path.length - 1) + " yol";
  $("routeSvg").innerHTML = graphSvg({ path: path, start: path[0], end: path[path.length - 1], selectedEdge: null });
}

function showRoute(id) {
  state.routeRecord = id;
  renderDonorDistributions();
  $("routeCard").scrollIntoView({ behavior: "smooth", block: "start" });
}

function resultItem(r) {
  const e = explainResult(r, true);
  return '<li class="' + e.css + '">' + icon(e.icon) + '<div class="grow"><div class="title">' + e.title +
    '</div><div class="sub">' + e.sub + "</div></div></li>";
}

async function startDonorDistribution() {
  const button = $("donorDistributeButton");
  button.disabled = true;
  const result = await run(function () { return api("/api/distribute", { locationId: me().id }); }, function (r) {
    return r.created > 0 ? r.created + " teslimat planlandı." : "Teslimat planlanamadı; ayrıntılar aşağıda.";
  });
  if (result && result.lostResults > 0) {
    toast(result.lostResults + " açıklama satırı gösterilemedi. Teslimatlar yine de kaydedildi.", "warn");
  }
  if (result) {
    state.donorResults = result;
    const latest = myDonorDistributions();
    state.routeRecord = result.created > 0 && latest.length > 0 ? latest[0].id : null;
    renderDonorDistributions();
  }
}

// ------------------------------------------------------------------ receiver panel
function isOpen(r) {
  return r.status === "Pending" || r.status === "Partial";
}

function myRequests() {
  const place = me();
  return allRequests()
    .filter(function (r) { return r.locationId === place.id; })
    .sort(function (a, b) { return b.id - a.id; });
}

function myDeliveries() {
  const mine = {};
  myRequests().forEach(function (r) { mine[r.id] = true; });
  return state.distributions.filter(function (x) { return mine[x.requestId]; });
}

function deliveriesOf(request) {
  return state.distributions.filter(function (x) { return x.requestId === request.id; });
}

// A fully allocated request is only "received" after every delivery has been confirmed.
function requestStatus(r) {
  const waiting = withStatus(deliveriesOf(r), "Assigned").length;
  if (r.status === "Cancelled") return ["İptal Edildi", "gray"];
  if (r.status === "Expired") return ["Gıda Artık Mevcut Değil", "red"];
  if (r.status === "Failed") return ["Karşılanamadı", "red"];
  if (r.status === "Completed") return waiting > 0 ? ["Atandı · Teslimat Bekleniyor", "blue"] : ["Teslim Alındı", "green"];
  if (r.status === "Partial") return ["Kısmen Atandı", "blue"];
  return ["Onay Bekliyor", "amber"];
}

function statusBadge(entry) {
  return '<span class="badge ' + entry[1] + '">' + escapeHtml(entry[0]) + "</span>";
}

function myOpenRequestFor(donationId) {
  const place = me();
  return state.queue.find(function (r) { return r.donationId === donationId && r.locationId === place.id; });
}

// Food that can still be requested, in the order of the C++ priority queue (earliest deadline first).
function availableFoods() {
  return state.structures.priorityQueue
    .map(function (n) { return state.donations.find(function (d) { return d.id === n.donationId; }); })
    .filter(function (d) { return d && d.requestable > 0; });
}

function renderAvailableFoods() {
  const place = me();
  const incoming = withStatus(myDeliveries(), "Assigned");
  $("recvIncomingNote").classList.toggle("hidden", incoming.length === 0);
  $("recvIncomingText").textContent = incoming.length + " teslimat yolda (" + sumQuantity(incoming) +
    " porsiyon). Gıda size ulaştığında Teslimatlarım sayfasından teslim aldığınızı onaylayın.";

  const dismissed = (localStorage.getItem("replate.seen") || "").split(",");
  const lost = myRequests().filter(function (r) {
    return (r.status === "Expired" || r.status === "Failed") && dismissed.indexOf(String(r.id)) < 0;
  });
  state.lostRequests = lost;
  $("recvLostNote").classList.toggle("hidden", lost.length === 0);
  $("recvLostText").textContent = lost.map(function (r) { return r.foodName; }).join(", ") +
    (lost.length === 1 ? " talebiniz" : " taleplerinizi") +
    " karşılanamadı: gıda artık mevcut değil veya size zamanında ulaştırılamıyor. Aşağıdan başka bir gıda seçebilirsiniz.";

  const foods = availableFoods();
  $("foodGrid").innerHTML = foods.length === 0
    ? emptyBox("package", "Şu anda talep edilebilecek gıda yok. Bağışçılar yeni gıda eklediğinde burada görünür.")
    : foods.map(function (d) {
      const mine = myOpenRequestFor(d.id);
      return '<article class="donation-card">' +
        categoryTile(d.category, "donation-img", d.storage === "Soğuk" ? '<span class="badge blue">' + icon("snow") + "Soğuk saklama</span>" : "") +
        '<div class="donation-body"><h4>' + escapeHtml(d.foodName) + "</h4>" +
        '<div class="donation-meta">' +
        icon("store") + "<span>" + escapeHtml(d.donorName) + "</span>" +
        icon("box") + "<span>" + escapeHtml(d.category) + " · " + (d.storage === "Soğuk" ? "Buzdolabı gerekir" : "Normal saklama") + "</span>" +
        "</div>" +
        '<div class="food-amount"><strong>' + d.requestable + "</strong> porsiyon talep edilebilir</div>" +
        "<div>" + timeBadge(d.minutesLeft) + "</div></div>" +
        '<div class="donation-foot">' + (mine
          ? '<span class="grow">Bu gıda için ' + mine.remainingQuantity + " porsiyonluk talebiniz var.</span>"
          : '<span class="grow"></span><button class="btn btn-primary btn-sm" data-request="' + d.id + '">' + icon("plus") + "Talep Et</button>") +
        "</div></article>";
    }).join("");
  $("foodNote").textContent = place.name + " adına talep oluşturursunuz. Gıda " + place.name + " adresine teslim edilir.";
}

function dismissLost() {
  const seen = (localStorage.getItem("replate.seen") || "").split(",").filter(Boolean);
  (state.lostRequests || []).forEach(function (r) { seen.push(String(r.id)); });
  localStorage.setItem("replate.seen", seen.join(","));
  renderAvailableFoods();
}

function openRequestDialog(donationId) {
  const d = state.donations.find(function (x) { return x.id === donationId; });
  if (!d) return;
  const place = me();
  const form = $("requestForm");
  form.reset();
  form.donationId.value = d.id;
  form.quantity.max = d.requestable;
  form.quantity.value = Math.min(10, d.requestable);
  $("requestFood").innerHTML = categoryTile(d.category, "row-thumb") + '<div class="grow"><div class="title">' + escapeHtml(d.foodName) +
    '</div><div class="muted small">' + escapeHtml(d.donorName) + " · " + formatMinutesLeft(d.minutesLeft) + "</div></div>";
  $("requestMax").textContent = "En fazla " + d.requestable + " porsiyon talep edebilirsiniz.";
  $("requestFridge").classList.toggle("hidden", d.storage !== "Soğuk");
  $("requestWho").textContent = "Talep sahibi: " + place.name + " · " + receiverTypeName(place.type);
  $("requestModal").classList.remove("hidden");
  form.quantity.focus();
}

function closeRequestDialog() {
  $("requestModal").classList.add("hidden");
}

async function submitRequest(event) {
  event.preventDefault();
  const form = $("requestForm");
  const body = {
    donationId: Number(form.donationId.value),
    quantity: Number(form.quantity.value),
    locationId: me().id,
    hasRefrigeration: form.hasRefrigeration.checked
  };
  const button = $("requestSubmit");
  button.disabled = true;
  const result = await run(function () { return api("/api/requests/add", body); }, function (r) {
    return r.request.foodName + " için " + r.request.requestedQuantity + " porsiyonluk talebiniz alındı.";
  });
  button.disabled = false;
  if (result) {
    closeRequestDialog();
    location.hash = "#talep/taleplerim";
  }
}

function renderMyRequests() {
  const requests = myRequests();
  $("recvRequestList").innerHTML = requests.length === 0
    ? '<div class="card">' + emptyBox("clipboard", "Henüz talebiniz yok. Mevcut Gıdalar sayfasından bir gıda seçebilirsiniz.") + "</div>"
    : requests.map(requestCard).join("");
}

function requestCard(r) {
  const deliveries = deliveriesOf(r);
  const allocated = sumQuantity(deliveries.filter(function (x) { return x.status !== "Expired"; }));
  const received = sumQuantity(withStatus(deliveries, "Delivered"));
  const percent = r.requestedQuantity > 0 ? Math.round((allocated / r.requestedQuantity) * 100) : 0;
  const open = isOpen(r);
  let note = "";
  if (open) note = "Bağışçı dağıtımı başlattığında talebiniz geliş sırasına göre değerlendirilir. Genel sıradaki yeri: <strong>" + r.queuePosition + "</strong>.";
  if (r.status === "Expired") note = "Bu gıdanın son tüketim zamanı geçti ve size teslim edilemedi. Başka bir gıda seçebilirsiniz.";
  if (r.status === "Failed") note = "Bu gıda size ulaştırılamadı (rota, teslim süresi veya saklama koşulu uygun değil). Başka bir gıda seçebilirsiniz.";
  if (r.donationId === -1) note = "Bu talep eski sürümde oluşturulmuş genel bir taleptir ve belirli bir gıdaya bağlı değildir. İptal edip Mevcut Gıdalar'dan seçim yapabilirsiniz.";
  const title = r.foodName ? r.foodName + " · " + r.requestedQuantity + " porsiyon" : r.category + " · " + r.requestedQuantity + " porsiyon";
  return '<article class="card request-card">' +
    '<div class="request-head">' + categoryTile(r.category, "row-thumb") +
    '<div class="grow"><h4>' + escapeHtml(title) + "</h4>" +
    '<div class="muted small">' + (r.donorName ? escapeHtml(r.donorName) + " · " : "") + formatDateTime(r.createdAt) + "</div></div>" +
    statusBadge(requestStatus(r)) + "</div>" +
    '<div class="small">Atanan: <strong>' + allocated + "</strong> · Teslim alınan: <strong>" + received + "</strong> porsiyon</div>" +
    '<div class="progress"><div style="width:' + percent + '%"></div></div>' +
    (note ? '<p class="muted small">' + note + "</p>" : "") +
    (deliveries.length === 0 ? "" : '<ul class="delivery-list">' + deliveries.map(function (x) {
      return "<li><span>" + x.quantity + " porsiyon · " + formatDistance(x.distance) + "</span>" + badge(DISTRIBUTION_STATUS, x.status) + "</li>";
    }).join("") + "</ul>") +
    '<div class="request-foot">' +
    (r.status === "Expired" || r.status === "Failed" ? '<a class="btn btn-secondary btn-sm" href="#talep/gidalar">' + icon("package") + "Başka Gıda Seç</a>" : "") +
    (open ? '<button class="btn btn-danger-soft btn-sm" data-cancel="' + r.id + '">' + icon("ban") + "Talebi İptal Et</button>" : "") +
    "</div></article>";
}

async function cancelRequest(id) {
  const r = state.queue.find(function (x) { return x.id === id; });
  if (!r) return;
  const ok = await confirmDialog("Talep iptal edilsin mi?", (r.foodName || r.category) +
    " talebiniz iptal edilecek ve ayrılan porsiyonlar başka talep sahiplerine açılacak.", "İptal Et");
  if (ok) await run(function () { return api("/api/requests/cancel", { id: id }); }, "Talebiniz iptal edildi.");
}

function renderMyDeliveries() {
  const deliveries = myDeliveries();
  $("recvDeliveryTable").innerHTML = deliveries.length === 0
    ? '<tr><td colspan="7">' + emptyBox("truck", "Henüz size atanmış gıda yok.") + "</td></tr>"
    : deliveries.map(function (x) {
      return "<tr><td><strong>" + escapeHtml(x.foodName) + '</strong><div class="muted small">' + formatDateTime(x.createdAt) +
        "</div></td><td>" + escapeHtml(x.donorName) + '</td><td class="num">' + x.quantity + '</td><td class="num">' +
        formatDistance(x.distance) + '</td><td class="route-text">' + escapeHtml(routeNames(x.route)) + "</td><td>" +
        badge(DISTRIBUTION_STATUS, x.status) + "</td><td>" +
        (x.status === "Assigned" ? '<button class="btn btn-primary btn-sm" data-deliver="' + x.id + '">' + icon("check") + "Teslim Aldım</button>" : "") +
        "</td></tr>";
    }).join("");
}

function confirmDelivery(id) {
  run(function () { return api("/api/distributions/deliver", { id: id }); }, "Teslim alındı olarak kaydedildi. Teşekkürler!");
}

// ------------------------------------------------------------------ distribution
function renderDistribution() {
  // Donations in the order of the C++ priority queue (earliest deadline first).
  const pq = state.structures.priorityQueue;
  $("pendingDonations").innerHTML = pq.length === 0
    ? emptyBox("package", "Dağıtılmayı bekleyen bağış yok.")
    : '<div class="mini-list">' + pq.map(function (node, index) {
      const d = state.donations.find(function (x) { return x.id === node.donationId; }) || {};
      return '<div class="mini-item"><span class="order">' + (index + 1) + "</span>" + categoryTile(d.category, "row-thumb") +
        '<div class="grow"><div class="title">D' + d.id + " · " + escapeHtml(d.foodName) +
        '</div><div class="sub">' + escapeHtml(d.donorName) + " · " + escapeHtml(d.category) + (d.storage === "Soğuk" ? " · Soğuk" : "") +
        '</div></div><div style="text-align:right"><strong>' + d.quantity + ' porsiyon</strong><div class="sub">' +
        formatMinutesLeft(node.minutesLeft) + "</div></div></div>";
    }).join("") + "</div>";

  $("pendingRequests").innerHTML = state.queue.length === 0
    ? emptyBox("inbox", "Bekleyen talep yok.")
    : '<div class="mini-list">' + state.queue.map(function (r) {
      return '<div class="mini-item"><span class="order">' + r.queuePosition + '</span><div class="grow"><div class="title">T' + r.id +
        " · " + escapeHtml(r.beneficiaryName) + '</div><div class="sub">D' + r.donationId + " " + escapeHtml(r.foodName) + " · " + escapeHtml(r.donorName) +
        (r.hasRefrigeration ? " · Buzdolabı var" : "") + '</div></div><div style="text-align:right"><strong>' + r.remainingQuantity +
        ' porsiyon</strong><div class="sub">' + badge(REQUEST_STATUS, r.status) + "</div></div></div>";
    }).join("") + "</div>";

  $("distributeButton").disabled = pq.length === 0 || state.queue.length === 0;
  renderResults();

  $("distributionTable").innerHTML = state.distributions.length === 0
    ? '<tr><td colspan="8">' + emptyBox("truck", "Henüz dağıtım kaydı yok.") + "</td></tr>"
    : state.distributions.map(function (d) {
      return "<tr><td>#" + d.id + "</td><td>" + escapeHtml(d.donorName) + "</td><td>" + escapeHtml(d.foodName) +
        "</td><td>" + escapeHtml(d.beneficiaryName) + '</td><td class="num">' + d.quantity + '</td><td class="num">' +
        formatDistance(d.distance) + '</td><td class="route-text">' + escapeHtml(routeNames(d.route)) + "</td><td>" +
        badge(DISTRIBUTION_STATUS, d.status) + "</td></tr>";
    }).join("");
}

async function startDistribution() {
  const button = $("distributeButton");
  button.disabled = true;
  const result = await run(function () { return api("/api/distribute", {}); }, function (r) {
    return r.created > 0 ? r.created + " yeni dağıtım ataması yapıldı." : "Uygun eşleşme bulunamadı.";
  });
  if (result && result.lostResults > 0) {
    toast(result.lostResults + " açıklama satırı gösterilemedi (sonuç listesi dolu). Atamalar yine de kaydedildi.", "warn");
  }
  if (result) {
    state.lastResults = result;
    renderResults();
    $("resultCard").scrollIntoView({ behavior: "smooth", block: "start" });
  }
}

// The academic section shows record numbers (D = donation, T = request); the donor panel does not.
function explainResult(r, plain) {
  const food = "<strong>" + (plain ? "" : "D" + r.donationId + " ") + escapeHtml(r.foodName) + "</strong>";
  const who = "<strong>" + (plain ? "" : "T" + r.requestId + " ") + escapeHtml(r.beneficiaryName) + "</strong>";
  switch (r.reason) {
    case "MATCHED":
      return {
        css: "ok", icon: "checkCircle",
        title: food + " → " + who + ": " + r.quantity + " porsiyon atandı",
        sub: "Talep " + r.queuePosition + ". sıradaydı. Rota: " + escapeHtml(routeNames(r.route)) + " · " +
          formatDistance(r.distance) + " · tahmini teslim " + r.travelMinutes + " dk. Bağışta kalan: " + r.donationLeft +
          ", talepte kalan: " + r.requestLeft + " porsiyon."
      };
    case "NO_REFRIGERATION":
      return { css: "skip", icon: "snow", title: who + " için talep karşılanamadı (" + r.queuePosition + ". sıra)",
        sub: escapeHtml(r.foodName) + " soğuk saklama gerektiriyor, ancak talep sahibinin buzdolabı yok. Ayrılan porsiyonlar serbest bırakıldı." };
    case "UNREACHABLE":
      return { css: "skip", icon: "route", title: who + " için talep karşılanamadı (" + r.queuePosition + ". sıra)",
        sub: "Ulaşım ağında " + escapeHtml(r.donorName) + " ile talep sahibi arasında yol yok. Ayrılan porsiyonlar serbest bırakıldı." };
    case "TOO_LATE":
      return { css: "skip", icon: "hourglass", title: food + " → " + who + " zamanında ulaşamaz",
        sub: "En kısa yol " + formatDistance(r.distance) + ", tahmini teslim " + r.travelMinutes +
          " dk. Gıda son güvenli tüketim zamanından önce teslim edilemeyeceği için atanmadı; talep kapatıldı." };
    case "NO_REQUEST":
      return { css: "fail", icon: "info", title: food + " için bekleyen talep yok",
        sub: "Bu gıdayı henüz kimse talep etmedi; bağış talep edilebilir olarak listede kalıyor." };
    case "HISTORY_FULL":
      return { css: "fail", icon: "alert", title: "Dağıtım kayıt kapasitesi doldu", sub: "Yeni kayıt eklenemiyor; demo verisini sıfırlayın." };
    default:
      return { css: "fail", icon: "info", title: escapeHtml(r.reason), sub: "" };
  }
}

function renderResults() {
  const result = state.lastResults;
  if (!result) return;
  $("resultCard").classList.remove("hidden");
  const matched = result.results.filter(function (r) { return r.success; });
  const portions = matched.reduce(function (sum, r) { return sum + r.quantity; }, 0);
  $("resultSummary").textContent = matched.length + " eşleşme · " + portions + " porsiyon · " +
    (result.results.length - matched.length) + " açıklama";
  $("flowDiagram").innerHTML = matched.length === 0 ? "" : flowSvg(matched);
  $("flowDiagram").classList.toggle("hidden", matched.length === 0);
  $("resultList").innerHTML = result.results.length === 0
    ? "<li>" + icon("info") + '<div class="grow">Değerlendirilecek bağış bulunamadı.</div></li>'
    : result.results.map(function (r) {
      const e = explainResult(r);
      return '<li class="' + e.css + '">' + icon(e.icon) + '<div class="grow"><div class="title">' + e.title +
        '</div><div class="sub">' + e.sub + "</div></div></li>";
    }).join("");
}

// Draws donors on the left, beneficiaries on the right and a line for every assignment.
function flowSvg(matched) {
  const donors = [];
  const receivers = [];
  matched.forEach(function (r) {
    if (donors.indexOf(r.donationId) < 0) donors.push(r.donationId);
    if (receivers.indexOf(r.requestId) < 0) receivers.push(r.requestId);
  });
  const width = 960, boxW = 290, boxH = 44, gap = 14;
  const height = Math.max(donors.length, receivers.length) * (boxH + gap) + 50;
  const yOf = function (list, id) {
    const offset = (height - 30 - list.length * (boxH + gap)) / 2;
    return 30 + offset + list.indexOf(id) * (boxH + gap);
  };
  let svg = '<svg viewBox="0 0 ' + width + " " + height + '" width="100%" style="min-width:720px">';
  svg += '<text x="10" y="18" font-size="12" fill="#6B7280" font-weight="600">BAĞIŞLAR (son tüketim zamanına göre)</text>';
  svg += '<text x="' + (width - 10) + '" y="18" font-size="12" fill="#6B7280" font-weight="600" text-anchor="end">ALICILAR (geliş sırasına göre)</text>';
  const labels = [];  // label positions already used, to avoid overlapping labels
  let lines = "", labelSvg = "";
  matched.forEach(function (r) {
    const y1 = yOf(donors, r.donationId) + boxH / 2;
    const y2 = yOf(receivers, r.requestId) + boxH / 2;
    const x1 = 10 + boxW, x2 = width - 10 - boxW, mid = (x1 + x2) / 2;
    const strokeWidth = 2 + Math.min(r.quantity, 40) / 6;
    lines += '<path d="M' + x1 + " " + y1 + " C" + mid + " " + y1 + " " + mid + " " + y2 + " " + x2 + " " + y2 +
      '" fill="none" stroke="#037D2E" stroke-opacity="0.55" stroke-width="' + strokeWidth + '"/>';
    // Point on the cubic curve at parameter t; try several t values until the label is free.
    const point = function (t) {
      const u = 1 - t;
      return {
        x: u * u * u * x1 + 3 * u * u * t * mid + 3 * u * t * t * mid + t * t * t * x2,
        y: u * u * u * y1 + 3 * u * u * t * y1 + 3 * u * t * t * y2 + t * t * t * y2
      };
    };
    const tries = [0.5, 0.3, 0.7, 0.18, 0.82, 0.4, 0.6];
    let p = point(0.5);
    for (let i = 0; i < tries.length; i++) {
      const candidate = point(tries[i]);
      const free = labels.every(function (l) { return Math.abs(l.x - candidate.x) > 90 || Math.abs(l.y - candidate.y) > 25; });
      if (free) { p = candidate; break; }
    }
    labels.push(p);
    labelSvg += '<rect x="' + (p.x - 42) + '" y="' + (p.y - 11) + '" width="84" height="22" rx="4" fill="#fff" stroke="#B9DE96"/>' +
      '<text x="' + p.x + '" y="' + (p.y + 4) + '" font-size="12" font-weight="700" fill="#0B4D22" text-anchor="middle">' +
      r.quantity + " porsiyon</text>";
  });
  svg += lines + labelSvg;
  const box = function (x, y, title, sub, color) {
    return '<rect x="' + x + '" y="' + y + '" width="' + boxW + '" height="' + boxH + '" rx="6" fill="#fff" stroke="' + color + '" stroke-width="1.5"/>' +
      '<rect x="' + x + '" y="' + y + '" width="5" height="' + boxH + '" rx="2" fill="' + color + '"/>' +
      '<text x="' + (x + 14) + '" y="' + (y + 18) + '" font-size="13" font-weight="700" fill="#111827">' + escapeHtml(title) + "</text>" +
      '<text x="' + (x + 14) + '" y="' + (y + 34) + '" font-size="11" fill="#6B7280">' + escapeHtml(sub) + "</text>";
  };
  donors.forEach(function (id) {
    const r = matched.find(function (m) { return m.donationId === id; });
    svg += box(10, yOf(donors, id), clip("D" + id + " · " + r.foodName, 34), clip(r.donorName, 42), "#037D2E");
  });
  receivers.forEach(function (id) {
    const forRequest = matched.filter(function (m) { return m.requestId === id; });
    const last = forRequest[forRequest.length - 1];
    const received = forRequest.reduce(function (sum, m) { return sum + m.quantity; }, 0);
    const sub = received + " porsiyon aldı · " + (last.requestLeft === 0 ? "talep tamamlandı" : "kalan ihtiyaç " + last.requestLeft);
    svg += box(width - 10 - boxW, yOf(receivers, id), clip("T" + id + " · " + last.beneficiaryName, 34), sub, "#2563EB");
  });
  return svg + "</svg>";
}

function clip(text, max) {
  return text.length > max ? text.substr(0, max - 1) + "…" : text;
}

// ------------------------------------------------------------------ network graph
function graphSvg(options) {
  const pathEdges = {};
  for (let i = 0; i + 1 < options.path.length; i++) {
    const a = options.path[i], b = options.path[i + 1];
    pathEdges[Math.min(a, b) + "-" + Math.max(a, b)] = true;
  }
  const onPath = {};
  options.path.forEach(function (id) { onPath[id] = true; });
  let svg = "";
  state.edges.forEach(function (e) {
    const a = findLocation(e.from), b = findLocation(e.to);
    if (!a || !b) return;
    const key = e.from + "-" + e.to;
    let css = "edge";
    if (pathEdges[key]) css += " path";
    if (options.selectedEdge === key) css += " selected";
    svg += '<g class="' + css + '" data-edge="' + key + '"><line x1="' + a.x + '" y1="' + a.y + '" x2="' + b.x + '" y2="' + b.y + '"/>' +
      '<line x1="' + a.x + '" y1="' + a.y + '" x2="' + b.x + '" y2="' + b.y + '" stroke="transparent" style="stroke:transparent;stroke-width:16"/>' +
      '<text x="' + (a.x + b.x) / 2 + '" y="' + ((a.y + b.y) / 2 - 6) + '" text-anchor="middle">' + formatDistance(e.distance) + "</text></g>";
  });
  state.locations.forEach(function (l) {
    const type = LOCATION_TYPES[l.type];
    let css = "node";
    if (options.start === l.id) css += " start";
    if (options.end === l.id) css += " end";
    if (options.path.length > 0 && !onPath[l.id]) css += " dim";
    svg += '<g class="' + css + '" data-node="' + l.id + '" transform="translate(' + l.x + "," + l.y + ')">';
    if (l.type === "intersection") {
      svg += '<circle class="ring" r="16"/><rect x="-9" y="-9" width="18" height="18" rx="3" fill="' + type.color + '"/>';
    } else {
      svg += '<circle class="ring" r="25"/><circle r="19" fill="' + type.color + '"/>' +
        '<text y="5" text-anchor="middle" style="fill:#fff;stroke:none;font-size:14px;font-weight:700">' + type.letter + "</text>";
    }
    svg += '<text y="' + (l.type === "intersection" ? 28 : 40) + '" text-anchor="middle">' + escapeHtml(l.name) + "</text>";
    svg += "<title>" + escapeHtml(l.name) + " · " + type.label + "</title></g>";
  });
  return svg;
}

function renderNetwork() {
  $("legend").innerHTML = Object.keys(LOCATION_TYPES).map(function (key) {
    const t = LOCATION_TYPES[key];
    return '<span><i class="' + (key === "intersection" ? "square" : "") + '" style="background:' + t.color + '"></i>' + t.label + "</span>";
  }).join("") + '<span><i style="background:#037D2E;border-radius:2px;height:4px;width:16px"></i>En kısa yol</span>';
  $("networkSvg").innerHTML = graphSvg({
    path: state.routePath, start: state.routeStart, end: state.routeEnd, selectedEdge: state.selectedEdge
  });
}

async function computeRoute() {
  const from = Number($("routeFrom").value), to = Number($("routeTo").value);
  state.routeStart = from;
  state.routeEnd = to;
  try {
    const r = await api("/api/graph/route", { from: from, to: to });
    if (!r.reachable) {
      state.routePath = [];
      $("routeResult").innerHTML = '<div class="route-box warn"><strong>' + icon("alert") + " Ulaşılamaz</strong><p class=\"small\">" +
        escapeHtml(locationName(from)) + " ile " + escapeHtml(locationName(to)) +
        " arasında yol yok. Bu iki konum ulaşım ağında birbirine bağlı değil.</p></div>";
    } else {
      state.routePath = r.path;
      $("routeResult").innerHTML = '<div class="route-box"><div class="big">' + formatDistance(r.distance) + '</div><div class="small muted">' +
        (r.path.length - 1) + " yol · tahmini teslim " + r.minutes + " dk (20 km/sa + 10 dk hazırlık)</div>" +
        '<ol class="route-steps">' + r.path.map(function (id) { return "<li>" + escapeHtml(locationName(id)) + "</li>"; }).join("") + "</ol></div>";
    }
    renderNetwork();
  } catch (e) {
    toast(e.message, "error");
  }
}

function clearRoute() {
  state.routePath = [];
  state.routeStart = null;
  state.routeEnd = null;
  $("routeResult").innerHTML = "";
}

function onGraphClick(event) {
  const nodeEl = event.target.closest("[data-node]");
  const edgeEl = event.target.closest("[data-edge]");
  if (nodeEl) {
    const id = Number(nodeEl.dataset.node);
    if (state.routeStart === null || state.routeEnd !== null) {
      // first click (or a new selection): choose the start
      clearRoute();
      state.routeStart = id;
      $("routeFrom").value = id;
      renderNetwork();
    } else if (id !== state.routeStart) {
      $("routeTo").value = id;
      computeRoute();
    }
  } else if (edgeEl) {
    const parts = edgeEl.dataset.edge.split("-");
    const edge = state.edges.find(function (e) { return e.from === Number(parts[0]) && e.to === Number(parts[1]); });
    state.selectedEdge = edgeEl.dataset.edge;
    $("edgeFrom").value = parts[0];
    $("edgeTo").value = parts[1];
    if (edge) $("edgeForm").distance.value = edge.distance;
    renderNetwork();
  }
}

async function changeEdge(action) {
  const form = $("edgeForm");
  const body = { action: action, from: Number(form.from.value), to: Number(form.to.value), distance: Number(form.distance.value) };
  const exists = state.edges.some(function (e) {
    return e.from === Math.min(body.from, body.to) && e.to === Math.max(body.from, body.to);
  });
  if (action === "remove") {
    const ok = await confirmDialog("Yol kaldırılsın mı?", locationName(body.from) + " ile " + locationName(body.to) +
      " arasındaki yol ulaşım ağından kaldırılacak.", "Kaldır");
    if (!ok) return;
  }
  const message = action === "remove" ? "Yol kaldırıldı." : exists ? "Yol mesafesi güncellendi." : "Yeni yol eklendi.";
  const result = await run(function () { return api("/api/graph/edge", body); }, message);
  if (result) {
    state.selectedEdge = null;
    if (state.routeStart !== null && state.routeEnd !== null) computeRoute();
  }
}

// ------------------------------------------------------------------ data structures page
function dsSection(info, visualHtml) {
  return '<section class="ds-section"><div class="ds-head"><div><h3>' + icon(info.icon) + escapeHtml(info.name) +
    '</h3><p class="muted">' + info.purpose + '</p></div><span class="file">' + info.file + "</span></div>" +
    '<div class="ds-info"><div><strong>Temel işlemler</strong><code>' + info.operations + "</code></div>" +
    "<div><strong>Zaman karmaşıklığı</strong>" + info.complexity + "</div>" +
    "<div><strong>Anlık durum</strong>" + info.current + "</div></div>" +
    '<div class="ds-visual">' + visualHtml + "</div></section>";
}

function renderStructures() {
  const s = state.structures;
  $("noticeBox").classList.toggle("hidden", !state.stats.notice || state.noticeDismissed === true);
  $("noticeText").textContent = state.stats.notice || "";
  let html = "";

  // Linked list: the C++ server walks head -> next and sends every node with its real next id.
  const ll = s.linkedList;
  const llHead = ll.length ? ll[0].id : null;
  const llTail = ll.length ? ll[ll.length - 1].id : null;
  let chain = '<div class="chain"><span class="label">HEAD</span><span class="arrow">→</span>';
  ll.forEach(function (n) {
    const isTail = n.next === null;
    chain += '<div class="lnode' + (n.status === "Expired" ? " expired" : "") + '">' +
      (isTail ? '<span class="tag">TAIL</span>' : "") +
      '<div class="data"><b>D' + n.id + "</b>" + escapeHtml(clip(n.foodName, 16)) + '<br><span class="muted">' +
      (DONATION_STATUS[n.status] || [n.status])[0] + "</span></div>" +
      '<div class="ptr">next<br>' + (n.next === null ? "NULL" : "D" + n.next) + "</div></div>" +
      '<span class="arrow">→</span>';
  });
  chain += '<span class="null">NULL</span></div>';
  html += dsSection({
    icon: "package", name: "Tek Yönlü Bağlı Liste (Linked List)", file: "backend/LinkedList.cpp",
    purpose: "Tüm bağışları (süresi dolmuş ve dağıtılmış olanlar dahil) saklar. Her düğüm bir Donation ve sonraki düğüme işaretçi tutar. " +
      "Bağışçı Paneli → Bağışlarım sayfasındaki arama da bu listede baştan sona yürüyerek yapılır (search).",
    operations: "addDonation, deleteDonation, findDonation, updateDonation, search, displayDonations, getSize, clear",
    complexity: "Ekleme O(n) (sona kadar yürür) · Arama/Silme/Güncelleme O(n) · search O(n)",
    current: "Boyut: " + ll.length + " · HEAD: " + (llHead === null ? "NULL" : "D" + llHead) + " · TAIL: " + (llTail === null ? "NULL" : "D" + llTail)
  }, ll.length === 0 ? '<div class="chain"><span class="label">HEAD</span><span class="arrow">→</span><span class="null">NULL</span></div>' : chain);

  // Priority queue
  const pq = s.priorityQueue;
  let pqHtml = '<div class="chain"><span class="label">FRONT (en acil)</span><span class="arrow">→</span>';
  pq.forEach(function (n, i) {
    const nextNode = pq[i + 1];
    pqHtml += '<div class="lnode"><div class="data"><b>D' + n.donationId + "</b>" + escapeHtml(clip(n.foodName, 16)) +
      '<br><span class="muted">' + n.deadline.substr(11, 5) + " · " + formatMinutesLeft(n.minutesLeft).replace(" kaldı", "") + "</span></div>" +
      '<div class="ptr">next<br>' + (nextNode ? "D" + nextNode.donationId : "NULL") + '</div></div><span class="arrow">→</span>';
  });
  pqHtml += '<span class="null">NULL</span></div>';
  html += dsSection({
    icon: "clock", name: "Öncelikli Kuyruk (Priority Queue)", file: "backend/PriorityQueue.cpp",
    purpose: "Dağıtılabilir bağışları son güvenli tüketim zamanına göre sıralı bağlı liste olarak tutar. En erken süresi dolan önce çıkar; eşitlikte eski bağış önce gelir.",
    operations: "enqueue (sıralı ekleme), dequeue, peek, removeById, isEmpty, displayQueue",
    complexity: "enqueue O(n) · dequeue O(1) · peek O(1) · removeById O(n)",
    current: "Boyut: " + pq.length + (pq.length ? " · Önde: D" + pq[0].donationId : " · Boş")
  }, pqHtml);

  // FIFO queue
  const q = s.queue;
  let qHtml = '<div class="chain"><span class="label">FRONT</span><span class="arrow">→</span>';
  q.forEach(function (n, i) {
    qHtml += '<div class="lnode">' + (i === q.length - 1 ? '<span class="tag">REAR</span>' : "") +
      '<div class="data"><b>T' + n.id + "</b>" + escapeHtml(clip(n.beneficiaryName, 18)) + '<br><span class="muted">' +
      "→ D" + n.donationId + " · " + n.remaining + " porsiyon</span></div><div class=\"ptr\">next<br>" + (q[i + 1] ? "T" + q[i + 1].id : "NULL") + "</div></div><span class=\"arrow\">→</span>";
  });
  qHtml += '<span class="null">NULL</span></div>';
  html += dsSection({
    icon: "clipboard", name: "Kuyruk (FIFO Queue)", file: "backend/Queue.cpp",
    purpose: "Talepleri geliş sırasına göre tutar; her talep belirli bir bağışa bağlıdır (donationId) ve kalan miktarı o bağıştan porsiyon ayırır. " +
      "Dağıtımda her bağış için kuyruktaki talep sayısı kadar dequeue yapılır: yalnızca o bağışa ait talepler değerlendirilir, " +
      "hâlâ ihtiyacı olan talep enqueue ile sona eklenir, tamamlanan veya karşılanamayan talep geçmiş kuyruğuna taşınır. " +
      "Bir tur sonunda talepler yine aynı sıradadır. İptal (removeById) de aynı dequeue/enqueue turuyla yapılır.",
    operations: "enqueue, dequeue, peek, isEmpty, getSize, removeById, displayQueue, clear",
    complexity: "enqueue O(1) (rear işaretçisi) · dequeue O(1) · removeById O(n) · dağıtım turu O(n)",
    current: "Boyut: " + q.length + (q.length ? " · FRONT: T" + q[0].id + " · REAR: T" + q[q.length - 1].id : " · Boş")
  }, qHtml);

  // Stack: the server pops every item into a temporary stack and pushes it back, so the order is top -> bottom.
  const st = s.stack;
  let stackHtml = '<div class="stack-view"><div><div class="stack-col">';
  if (st.length === 0) stackHtml += '<div class="muted small" style="text-align:center;padding:10px">Yığın boş</div>';
  st.forEach(function (a, i) {
    const type = a.type === 1 ? "EKLE" : a.type === 2 ? "DÜZENLE" : "SİL";
    stackHtml += '<div class="stack-item' + (i === 0 ? " top" : "") + '"><span><b>[' + (st.length - 1 - i) + "] " + type + "</b> " +
      escapeHtml(a.description) + "</span>" + (i === 0 ? '<b style="color:#037D2E">← TOP</b>' : "") + "</div>";
  });
  stackHtml += '</div><div class="muted small" style="text-align:center;margin-top:6px">Dizi tabanlı yığın · kapasite ' + s.stackCapacity + "</div></div>" +
    '<div class="small muted" style="max-width:420px">Bağışçı Paneli → Bağışlarım sayfasındaki "Son İşlemi Geri Al" düğmesi pop() çağırır ve en üstteki işlemi tersine çevirir; düğme yalnızca en üstteki işlem o bağışçıya aitse etkindir. ' +
    "Yığın doluysa push reddedilir ve kullanıcı uyarılır. Gıda dağıtımı yapıldığında yığın temizlenir; dağıtım geri alınamaz.</div></div>";
  html += dsSection({
    icon: "undo", name: "Yığın (Stack) — Geri Alma", file: "backend/Stack.cpp",
    purpose: "Yalnızca bağış ekleme, düzenleme ve silme işlemlerini LIFO sırasıyla saklar. Talepler ve dağıtımlar geri alınmaz.",
    operations: "push, pop, peek, isEmpty, isFull, getSize, clear",
    complexity: "push O(1) · pop O(1) · peek O(1)",
    current: "Boyut: " + st.length + " / " + s.stackCapacity + (st.length ? " · TOP: " + escapeHtml(st[0].description) : "")
  }, stackHtml);

  // Graph: the table shows the exact integers stored in the C++ matrix (NO_EDGE = -1 means "no road").
  const n = state.matrix.length;
  let matrix = '<div class="matrix-wrap"><table class="matrix"><tr><th></th>';
  for (let j = 0; j < n; j++) matrix += '<th title="' + escapeHtml(locationName(j)) + '">' + j + "</th>";
  matrix += "</tr>";
  for (let i = 0; i < n; i++) {
    matrix += '<tr><th title="' + escapeHtml(locationName(i)) + '">' + i + "</th>";
    for (let j = 0; j < n; j++) {
      const w = state.matrix[i][j];
      const css = i === j ? "self" : w === state.noEdge ? "inf" : "val";
      matrix += '<td class="' + css + '">' + w + "</td>";
    }
    matrix += "</tr>";
  }
  matrix += "</table></div>";
  const names = '<ul class="small" style="margin:8px 0 0;padding-left:18px;columns:2">' +
    state.locations.map(function (l) { return "<li>" + l.id + ": " + escapeHtml(l.name) + "</li>"; }).join("") + "</ul>";
  html += dsSection({
    icon: "network", name: "Graf (Komşuluk Matrisi) ve Dijkstra", file: "backend/Graph.cpp",
    purpose: "Konumlar düğüm, yollar ağırlıklı (metre) ve yönsüz kenardır. matrix[i][j] iki konum arasındaki mesafedir; " +
      "yol yoksa NO_EDGE = " + state.noEdge + " tutulur. Tablo C++ dizisindeki sayıları aynen gösterir. " +
      "Talep oluşturulurken ve dağıtımda önce soğuk saklama kontrol edilir, ardından Dijkstra en kısa rotayı bulur.",
    operations: "addVertex, addEdge, removeEdge, getDistance, isValidVertex, getCount, dijkstra",
    complexity: "Kenar ekle/sil/oku O(1) · Dijkstra O(V²) (dist, visited, prev dizileri)",
    current: "Düğüm: " + state.locations.length + " / " + s.maxLocations + " · Kenar: " + state.edges.length
  }, '<div class="ds-graph-row"><div>' + matrix + names + '</div><div><svg viewBox="0 0 1100 620" id="miniGraph">' +
    graphSvg({ path: [], start: null, end: null, selectedEdge: null }) + "</svg></div></div>");

  $("structureSections").innerHTML = html;
}

// ------------------------------------------------------------------ events
function setup() {
  fillIcons(document);
  const categoryOptions = CATEGORIES.map(function (c) { return "<option>" + c + "</option>"; }).join("");
  document.querySelectorAll(".category-select").forEach(function (s) { s.innerHTML = categoryOptions; });
  $("noticeClose").addEventListener("click", function () {
    state.noticeDismissed = true;
    $("noticeBox").classList.add("hidden");
  });

  window.addEventListener("hashchange", showPage);
  $("identitySelect").addEventListener("change", changeIdentity);

  document.addEventListener("click", function (event) {
    const target = event.target.closest("button, a");
    if (!target || target.disabled) return;
    if (target.dataset.edit) editDonation(Number(target.dataset.edit));
    else if (target.dataset.delete) deleteDonation(Number(target.dataset.delete));
    else if (target.dataset.cancel) cancelRequest(Number(target.dataset.cancel));
    else if (target.dataset.deliver) confirmDelivery(Number(target.dataset.deliver));
    else if (target.dataset.request) openRequestDialog(Number(target.dataset.request));
    else if (target.dataset.route) showRoute(Number(target.dataset.route));
    else if (target.hasAttribute("data-close")) closeDialogs();
    else if (target.getAttribute("href") === "#bagisci/ekle") {
      event.preventDefault();
      openDonationDialog(null);
    }
  });
  document.addEventListener("keydown", function (event) {
    if (event.key === "Escape") {
      closeDialogs();
      $("confirmCancel").click();
    }
  });
  $("requestModal").addEventListener("click", function (event) { if (event.target.id === "requestModal") closeDialogs(); });
  $("donationModal").addEventListener("click", function (event) { if (event.target.id === "donationModal") closeDialogs(); });
  $("lostDismiss").addEventListener("click", dismissLost);

  $("donationForm").addEventListener("submit", submitDonation);
  $("requestForm").addEventListener("submit", submitRequest);
  $("donationSearchForm").addEventListener("submit", function (e) { e.preventDefault(); });
  $("donationSearch").addEventListener("input", searchDonations);
  $("statusFilter").addEventListener("change", searchDonations);
  $("undoButton").addEventListener("click", undoDonation);
  $("donorDistributeButton").addEventListener("click", startDonorDistribution);
  $("distributeButton").addEventListener("click", startDistribution);

  $("resetButton").addEventListener("click", async function () {
    const ok = await confirmDialog("Demo verisi sıfırlansın mı?",
      "Mevcut kayıtlar önce data klasörüne yedeklenir, ardından bağışlar, talepler, yollar ve dağıtımlar örnek verilerle yeniden oluşturulur. Son tüketim zamanları şimdiki saate göre hesaplanır.",
      "Sıfırla");
    if (!ok) return;
    state.lastResults = null;
    state.donorResults = null;
    $("resultCard").classList.add("hidden");
    clearRoute();
    const result = await run(function () { return api("/api/reset", {}); }, "Demo verisi yeniden yüklendi.");
    if (result && result.message) toast(result.message, "warn");
  });

  $("routeForm").addEventListener("submit", function (e) { e.preventDefault(); computeRoute(); });
  $("edgeForm").addEventListener("submit", function (e) { e.preventDefault(); changeEdge("add"); });
  $("removeEdgeButton").addEventListener("click", function () { changeEdge("remove"); });
  $("networkSvg").addEventListener("click", onGraphClick);

  showPage();
  // Keep "minutes left" and expirations current while the page is open.
  setInterval(function () {
    if (document.querySelector(".modal-backdrop:not(.hidden)")) return;
    refresh().catch(function () {});
  }, 60000);
}

document.addEventListener("DOMContentLoaded", setup);
