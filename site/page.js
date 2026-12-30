const languages = document.querySelectorAll("[data-language]");
function selectLanguage(lang) {
  document.documentElement.lang = lang;
  document.title = lang === "ru" ? "Silent Storm — Неофициальный ремастер" : "Silent Storm — Unofficial Remaster";
  for (const button of languages) {
    button.setAttribute("aria-pressed", button.dataset.language === lang);
  }
}
selectLanguage(document.documentElement.lang);
for (const button of languages) {
  button.addEventListener("click", () => {
    selectLanguage(button.dataset.language);
    try {
      localStorage.setItem("silent-storm-language", button.dataset.language);
    } catch { /* The switch also works without storage. */ }
  });
}

const platformButtons = document.querySelectorAll(".platforms button");
function selectPlatform(os) {
  for (const button of platformButtons) {
    const active = button.dataset.os === os;
    button.setAttribute("aria-pressed", active);
    document.getElementById(button.dataset.os).hidden = !active;
  }
  for (const note of document.querySelectorAll("[data-mac]")) {
    note.hidden = os !== "macos";
  }
  document.querySelector(".space").hidden = os === "android";
  document.querySelector("#desktop-steps").hidden = os === "android";
  document.querySelector("#android-steps").hidden = os !== "android";
}
for (const control of document.querySelectorAll("[data-os]")) {
  control.addEventListener("click", () => selectPlatform(control.dataset.os));
}
const device = navigator.userAgent;
selectPlatform(/Android/i.test(device) ? "android" : /Macintosh/i.test(device) ? "macos" :
  /Linux/i.test(device) ? "linux" : "windows");

const comparison = document.querySelector(".comparison");
const slider = comparison.querySelector("input");
const originalLabel = comparison.querySelector(".before");
const hdLabel = comparison.querySelector(".after");
function updateSplit() {
  const x = comparison.clientWidth * slider.valueAsNumber / 100;
  originalLabel.style.opacity = x > originalLabel.offsetLeft + originalLabel.offsetWidth ? 1 : 0;
  hdLabel.style.opacity = x < hdLabel.offsetLeft ? 1 : 0;
  comparison.style.setProperty("--split", slider.value + "%");
}
const resize = new ResizeObserver(updateSplit);
for (const element of [comparison, originalLabel, hdLabel]) resize.observe(element);
updateSplit();

// Scenes with damage stages have a separate image pair for each level.
const scenes = [
  { id: "courtyard", ru: "Двор", en: "Courtyard" },
  { id: "cobbles", ru: "Мостовая", en: "Cobbles", parallax: true },
  { id: "snow", ru: "Снег", en: "Snow", parallax: true },
  { id: "tracks", ru: "Колея", en: "Tracks", parallax: true },
  { id: "cottage", ru: "У дома", en: "Cottage" },
  { id: "tree", ru: "У столба", en: "By the pole", stages: 4 },
  { id: "meadow", ru: "Поляна", en: "Clearing" },
  { id: "road", ru: "Обочина", en: "Roadside", parallax: true },
  { id: "fork", ru: "Развилка", en: "Fork", parallax: true },
  { id: "bench", ru: "Скамейка", en: "Bench" },
  { id: "leaves", ru: "Листва", en: "Leaves" },
  { id: "bend", ru: "Поворот", en: "Bend", parallax: true },
  { id: "grass", ru: "Подлесок", en: "Undergrowth" },
  { id: "gravel", ru: "Гравий", en: "Gravel", parallax: true }
];
const gallery = document.querySelector("#compare");
const viewer = document.querySelector("dialog");
const strip = gallery.querySelector(".scenes");
const template = gallery.querySelector("#scene-button");
const count = gallery.querySelector(".scene-count");
const damage = gallery.querySelector(".damage");
const stages = damage.querySelectorAll("button");
const errorMessage = gallery.querySelector(".load-error");
const splitByFrame = new Map();
let current = 0;
let requested = 0;
let requestId = 0;

function imageBase(scene, stage) {
  return "assets/screenshots/" + scene.id + (scene.stages ? stage : "");
}

slider.addEventListener("input", () => {
  const scene = scenes[current];
  splitByFrame.set(imageBase(scene, scene.stage), slider.value);
  updateSplit();
});

const thumbs = scenes.map((scene, index) => {
  const button = template.content.firstElementChild.cloneNode(true);
  button.dataset.scene = scene.id;
  button.querySelector("img").src = imageBase(scene, 0) + "-thumb.webp";
  button.querySelector('[lang="ru"]').textContent = scene.ru;
  button.querySelector('[lang="en"]').textContent = scene.en;
  button.addEventListener("click", () => showScene(index));
  strip.append(button);
  return button;
});

function revealCurrent() {
  const thumb = thumbs[current];
  const min = thumb.offsetLeft + thumb.offsetWidth - strip.clientWidth;
  strip.scrollLeft = Math.max(min, Math.min(thumb.offsetLeft, strip.scrollLeft));
}
new ResizeObserver(revealCurrent).observe(strip);

function selectScene(index, stage) {
  current = index;
  const scene = scenes[index];
  scene.stage = stage;
  slider.value = splitByFrame.get(imageBase(scene, stage)) ?? slider.defaultValue;
  comparison.classList.toggle("parallax-on", !!scene.parallax);
  damage.hidden = !scene.stages;
  stages.forEach((button, i) => {
    button.hidden = i >= (scene.stages ?? 0);
    button.setAttribute("aria-pressed", i === stage);
  });
  thumbs.forEach((button, i) => {
    button.setAttribute("aria-pressed", i === index);
    button.tabIndex = i === index ? 0 : -1;
  });
  if (scene.stages) thumbs[index].querySelector("img").src = imageBase(scene, stage) + "-thumb.webp";
  count.textContent = String(index + 1).padStart(2, "0") + " / " + scenes.length;
  revealCurrent();
  updateSplit();
}
selectScene(0, 0);

// Keep the previous pair visible until both images from the latest request are ready.
async function showScene(index, stage = scenes[index].stage ?? 0) {
  const id = ++requestId;
  requested = index;
  errorMessage.hidden = true;
  const scene = scenes[index];
  const base = imageBase(scene, stage);
  const hd = new Image();
  const original = new Image();
  hd.alt = original.alt = "";
  original.className = "original";
  hd.src = base + (scene.parallax ? "-parallax.webp" : "-hd.webp");
  original.src = base + "-original.webp";
  try {
    await Promise.all([original.decode(), hd.decode()]);
  } catch {
    if (id === requestId) {
      requested = current;
      errorMessage.hidden = false;
    }
    return;
  }
  if (id !== requestId) return;
  comparison.querySelector(".layers").replaceChildren(hd, original);
  viewer.style.setProperty("--ratio", hd.naturalWidth + " / " + hd.naturalHeight);
  selectScene(index, stage);
}
stages.forEach((button, i) => button.addEventListener("click", () => showScene(current, i)));
const adjacent = delta => (requested + delta + scenes.length) % scenes.length;
gallery.querySelector(".prev").addEventListener("click", () => showScene(adjacent(-1)));
gallery.querySelector(".next").addEventListener("click", () => showScene(adjacent(1)));
strip.addEventListener("keydown", event => {
  const keys = { ArrowLeft: adjacent(-1), ArrowRight: adjacent(1), Home: 0, End: scenes.length - 1 };
  const index = keys[event.key];
  if (index === undefined) return;
  event.preventDefault();
  thumbs[index].focus({ preventScroll: true });
  showScene(index);
});

// Move the same controls into the dialog so the selected view and split persist.
const expand = comparison.querySelector(".expand");
expand.addEventListener("click", () => {
  if (viewer.open) {
    viewer.close();
  } else {
    gallery.style.height = gallery.offsetHeight + "px";
    viewer.append(...gallery.children);
    viewer.showModal();
    revealCurrent();
    slider.focus({ preventScroll: true });
  }
});
viewer.addEventListener("click", event => {
  if (event.target === viewer) viewer.close();
});
viewer.addEventListener("close", () => {
  gallery.append(...viewer.children);
  gallery.style.height = "";
  revealCurrent();
  expand.focus({ preventScroll: true });
});
