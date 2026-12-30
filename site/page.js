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
    describeScene();
    try {
      localStorage.setItem("silent-storm-language", button.dataset.language);
    } catch { /* The switch also works without storage. */ }
  });
}

const platformButtons = [...document.querySelectorAll(".platforms button")];
const device = navigator.userAgent;
const ios = /iPhone|iPad|iPod/i.test(device) ||
  (/Macintosh/i.test(device) && (navigator.maxTouchPoints > 1 || matchMedia("(pointer: coarse)").matches));
function detectedPlatform() {
  if (ios) return null;
  if (/Android/i.test(device)) return "android";
  if (/Macintosh/i.test(device)) return "macos";
  if (/Linux/i.test(device)) return "linux";
  if (/Windows NT/i.test(device)) return "windows";
  return null;
}

// Unlike the desktop launchers, the APK includes the release tag in its name.
const androidLink = document.querySelector("#android");
let apkRequest;
async function resolveApk() {
  androidLink.setAttribute("aria-busy", "true");
  const controller = new AbortController();
  const timeout = setTimeout(() => controller.abort(), 5000);
  try {
    const response = await fetch("https://api.github.com/repos/mrartanis/silent-storm-remaster/releases/latest", {
      signal: controller.signal, cache: "no-cache"
    });
    if (!response.ok) throw new Error("Release unavailable");
    const release = await response.json();
    const tag = release.tag_name;
    const file = `silent-storm-engine-${tag}-android-arm64.apk`;
    if (release.draft || release.prerelease || !/^v\d+(?:\.\d+)+$/.test(tag) ||
        !release.assets.some(asset => asset.name === file && asset.state === "uploaded")) {
      throw new Error("APK unavailable");
    }
    androidLink.href = new URL(`download/${tag}/${file}`, androidLink.href);
  } catch {
    // Keep the link to releases/latest if the API is blocked or rate-limited.
    androidLink.querySelector('[lang="ru"]').textContent = "Релиз на GitHub";
    androidLink.querySelector('[lang="en"]').textContent = "Release on GitHub";
  } finally {
    clearTimeout(timeout);
    androidLink.removeAttribute("aria-busy");
  }
}

androidLink.addEventListener("click", async event => {
  if (!androidLink.hasAttribute("aria-busy") || event.ctrlKey || event.metaKey || event.shiftKey || event.altKey) return;
  event.preventDefault();
  await apkRequest;
  if (!androidLink.hidden) location.assign(androidLink.href);
});

function selectPlatform(os) {
  if (os === "android" && !apkRequest) apkRequest = resolveApk();
  document.querySelector(".choose-platform").hidden = !!os;
  document.querySelector(".ios").hidden = !ios;
  document.querySelector(".setup").hidden = !os;
  for (const button of platformButtons) {
    const active = button.dataset.os === os;
    button.setAttribute("aria-pressed", active);
    document.getElementById(button.dataset.os).hidden = !active;
  }
  for (const note of document.querySelectorAll("[data-mac]")) {
    note.hidden = os !== "macos";
  }
  document.querySelector(".space").hidden = os === "android";
  document.querySelector(".android-note").hidden = os !== "android";
  document.querySelector("#desktop-steps").hidden = os === "android";
  document.querySelector("#android-steps").hidden = os !== "android";
}
function restorePlatform() {
  const os = new URLSearchParams(location.search).get("os");
  selectPlatform(platformButtons.some(button => button.dataset.os === os) ? os : detectedPlatform());
}
restorePlatform();
window.addEventListener("popstate", restorePlatform);

for (const control of document.querySelectorAll("[data-os]")) {
  control.addEventListener("click", event => {
    const link = control.matches("a");
    if (link && (event.ctrlKey || event.metaKey || event.shiftKey || event.altKey)) return;
    event.preventDefault();
    const url = new URL(location.href);
    url.searchParams.set("os", control.dataset.os);
    url.hash = "download";
    selectPlatform(control.dataset.os);
    // Local file previews can restrict updates to the query string.
    try {
      if (link) history.pushState(null, "", url);
      else history.replaceState(null, "", url);
    } catch { location.href = url; return; }
    if (link) {
      document.querySelector("#download").scrollIntoView();
      platformButtons.find(button => button.dataset.os === control.dataset.os).focus({ preventScroll: true });
    }
  });
}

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
  { id: "cobbles", ru: "Мостовая", en: "Cobbles", parallax: true,
    detail: ["Между камнями видны глубокие швы.", "The gaps between the cobblestones look deeper."] },
  { id: "courtyard", ru: "Двор", en: "Courtyard", wide: true,
    detail: ["Видны доски скамеек и кирпичи в стене дома.", "The bench slats and individual bricks stand out."] },
  { id: "snow", ru: "Снег", en: "Snow", parallax: true,
    detail: ["Следы колёс уходят вглубь снега.", "Wheel tracks sink into the snow."] },
  { id: "tracks", ru: "Колея", en: "Tracks", parallax: true,
    detail: ["На дороге у ящика видны отпечатки протектора.", "Tire tread marks stand out in the dirt by the crate."] },
  { id: "cottage", ru: "У дома", en: "Cottage",
    detail: ["У крыльца гуще трава, на стене видны отдельные камни.", "Thicker grass grows by the door. Individual stones stand out in the wall."] },
  { id: "tree", ru: "У столба", en: "By the pole", stages: 4,
    detail: ["У ствола видны отдельные травинки.", "Individual blades of grass stand out around the trunk."] },
  { id: "meadow", ru: "Поляна", en: "Clearing",
    detail: ["Между кустами видны пучки травы.", "Tufts of grass fill the gaps between bushes."] },
  { id: "road", ru: "Обочина", en: "Roadside", parallax: true,
    detail: ["По краям колеи видны комья земли.", "Clumps of dirt line the edges of the rut."] },
  { id: "fork", ru: "Развилка", en: "Fork", parallax: true,
    detail: ["На снегу отчётливо виден рисунок шин.", "The tread pattern is clearer in the snow."] },
  { id: "bench", ru: "Скамейка", en: "Bench",
    detail: ["За скамейкой гуще трава и листва.", "Grass and foliage look denser behind the bench."] },
  { id: "leaves", ru: "Листва", en: "Leaves",
    detail: ["В кроне дерева видны светлые и затенённые листья.", "Sunlit leaves stand out against shaded foliage."] },
  { id: "bend", ru: "Поворот", en: "Bend", parallax: true,
    detail: ["На повороте видны борозды от шин.", "Tire grooves run around the bend."] },
  { id: "grass", ru: "Подлесок", en: "Undergrowth",
    detail: ["В тени кустов видны длинные стебли травы.", "Long blades of grass stand out in the shade."] },
  { id: "gravel", ru: "Гравий", en: "Gravel", parallax: true,
    detail: ["На дорожке видны отдельные камешки.", "Individual pebbles stand out on the path."] }
];
const gallery = document.querySelector("#compare");
const viewer = document.querySelector("dialog");
const viewport = viewer.querySelector(".viewport");
const controls = [...gallery.children].filter(element => element !== comparison);
const layers = comparison.querySelector(".layers");
const strip = gallery.querySelector(".scenes");
const template = gallery.querySelector("#scene-button");
const count = gallery.querySelector(".scene-count");
const damage = gallery.querySelector(".damage");
const stages = damage.querySelectorAll("button");
const errorMessage = gallery.querySelector(".load-error");
const description = gallery.querySelector("#scene-description");
const loadStatus = gallery.querySelector("#load-status");
const splitByFrame = new Map();
let current = 0;
let requested = 0;
let requestId = 0;

function imageBase(scene, stage, large = false) {
  return "assets/screenshots/" + (large ? "large/" : "") + scene.id + (scene.stages ? stage : "");
}

slider.addEventListener("input", () => {
  const scene = scenes[current];
  splitByFrame.set(imageBase(scene, scene.stage), slider.value);
  updateSplit();
});

const thumbs = scenes.map((scene, index) => {
  const button = template.content.firstElementChild.cloneNode(true);
  button.dataset.scene = scene.id;
  const image = button.querySelector("img");
  if (scene.wide) { image.width = 456; image.height = 168; }
  image.src = imageBase(scene, 0) + "-thumb.webp";
  button.querySelector('[lang="ru"]').textContent = scene.ru;
  button.querySelector('[lang="en"]').textContent = scene.en;
  button.addEventListener("click", () => showScene(index));
  strip.append(button);
  return button;
});

function revealCurrent() {
  const thumb = thumbs[requested];
  const min = thumb.offsetLeft + thumb.offsetWidth - strip.clientWidth;
  strip.scrollLeft = Math.max(min, Math.min(thumb.offsetLeft, strip.scrollLeft));
}
new ResizeObserver(revealCurrent).observe(strip);

function describeScene() {
  const scene = scenes[current];
  const ru = document.documentElement.lang === "ru";
  const damageLevel = scene.stages ? (ru ? " Уровень повреждений " : " Damage level ") + scene.stage + "." : "";
  description.textContent = (ru
    ? scene.ru + ", кадр " + (current + 1) + " из " + scenes.length + ". " + scene.detail[0]
    : scene.en + ", scene " + (current + 1) + " of " + scenes.length + ". " + scene.detail[1]) + damageLevel;
}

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
  describeScene();
  revealCurrent();
  updateSplit();
}

// In portrait the two layers share a camera. The split is relative to the
// visible window, so moving the picture never moves the comparison handle.
const portrait = matchMedia("(orientation: portrait)");
const minus = viewer.querySelector(".zoom-out");
const plus = viewer.querySelector(".zoom-in");
const left = viewer.querySelector(".pan-left");
const right = viewer.querySelector(".pan-right");
let zoom = 3;
let fit = false;
let pan = 0.5;
let drag;

function ratio(scene) {
  return scene.wide ? 1520 / 560 : 1920 / 972;
}

function zoomLimit() {
  return Math.max(1, viewport.clientHeight * ratio(scenes[current]) / viewport.clientWidth);
}
function updateCamera() {
  const limit = zoomLimit();
  const scale = portrait.matches && !fit ? Math.min(zoom, limit) : 1;
  viewer.style.setProperty("--ratio", ratio(scenes[current]));
  viewer.style.setProperty("--zoom", scale);
  viewer.classList.toggle("zoomed", scale > 1);
  minus.disabled = scale <= 1;
  plus.disabled = scale >= limit;
  setPan(pan);
}
function setPan(value) {
  pan = Math.max(0, Math.min(1, value));
  layers.style.setProperty("--pan", pan * 100 + "%");
  left.disabled = !viewer.classList.contains("zoomed") || pan === 0;
  right.disabled = !viewer.classList.contains("zoomed") || pan === 1;
}
function panDistance() {
  return comparison.clientHeight * ratio(scenes[current]) - comparison.clientWidth;
}
function panBy(direction) {
  setPan(pan + direction * comparison.clientWidth / 2 / panDistance());
}
left.addEventListener("click", () => panBy(-1));
right.addEventListener("click", () => panBy(1));
layers.addEventListener("pointerdown", event => {
  if (!event.isPrimary || event.button !== 0 || !viewer.classList.contains("zoomed")) return;
  drag = { id: event.pointerId, start: event.clientX, pan, distance: panDistance() };
  layers.setPointerCapture(event.pointerId);
});
layers.addEventListener("pointermove", event => {
  if (drag?.id === event.pointerId) setPan(drag.pan + (drag.start - event.clientX) / drag.distance);
});
layers.addEventListener("pointerup", event => {
  if (drag?.id !== event.pointerId || Math.abs(drag.start - event.clientX) > 5) return;
  // A tap moves the divider. A drag away from the handle pans both images.
  setPan(drag.pan);
  const bounds = comparison.getBoundingClientRect();
  slider.value = Math.round((event.clientX - bounds.left) / bounds.width * 100);
  slider.dispatchEvent(new Event("input"));
});
layers.addEventListener("lostpointercapture", () => { drag = null; });

function changeZoom(delta) {
  const scale = fit ? 1 : Math.min(zoom, zoomLimit());
  const next = delta < 0 ? Math.ceil(scale) - 1 : Math.floor(scale) + 1;
  fit = next <= 1;
  if (!fit) zoom = next;
  updateCamera();
}
minus.addEventListener("click", () => changeZoom(-1));
plus.addEventListener("click", () => changeZoom(1));
viewer.querySelector(".fit").addEventListener("click", () => {
  fit = !fit;
  updateCamera();
});

async function loadPair(scene, stage, large) {
  const base = imageBase(scene, stage, large);
  const hd = new Image();
  const original = new Image();
  original.className = "original";
  hd.src = base + (scene.parallax ? "-parallax.webp" : "-hd.webp");
  original.src = base + "-original.webp";
  const pair = [hd, original];
  await Promise.all(pair.map(image => image.decode()));
  for (const image of pair) {
    image.alt = "";
    image.width = image.naturalWidth;
    image.height = image.naturalHeight;
  }
  return pair;
}

// Upgrade only the visible pair, without interrupting navigation or changing
// the split. Both sizes use the same crop. A missing upgrade is non-fatal.
let upgrading = null;
function upgradePair() {
  if (!viewer.open) return;
  const image = layers.firstElementChild;
  const scene = scenes[current];
  const width = Math.max(comparison.clientWidth, comparison.clientHeight * ratio(scene));
  if (width * devicePixelRatio <= image.naturalWidth || image.naturalWidth > 1920 || image === upgrading) return;
  upgrading = image;
  loadPair(scene, scene.stage, true).then(pair => {
    if (viewer.open && image === layers.firstElementChild) layers.replaceChildren(...pair);
  }).catch(() => { /* Keep the regular pair. */ });
}
new ResizeObserver(() => {
  if (viewer.open) updateCamera();
}).observe(viewport);
new ResizeObserver(upgradePair).observe(comparison);

let loadingTimer;
function clearLoading() {
  clearTimeout(loadingTimer);
  thumbs[requested].querySelector(".loading").hidden = true;
  loadStatus.textContent = "";
}

// Keep the previous pair visible until both images from the latest request are ready.
async function showScene(index, stage = scenes[index].stage ?? 0) {
  const id = ++requestId;
  clearLoading();
  requested = index;
  errorMessage.hidden = true;
  revealCurrent();
  loadingTimer = setTimeout(() => {
    thumbs[index].querySelector(".loading").hidden = false;
    loadStatus.textContent = document.documentElement.lang === "ru" ? "Загрузка…" : "Loading…";
  }, 250);
  let pair;
  try {
    pair = await loadPair(scenes[index], stage, false);
  } catch {
    if (id === requestId) {
      clearLoading();
      requested = current;
      errorMessage.hidden = false;
      revealCurrent();
    }
    return;
  }
  if (id !== requestId) return;
  clearLoading();
  layers.replaceChildren(...pair);
  if (index !== current) pan = 0.5;
  selectScene(index, stage);
  if (viewer.open) {
    updateCamera();
    upgradePair();
  }
}
selectScene(0, 0);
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
    fit = false;
    zoom = 3;
    pan = 0.5;
    viewport.append(comparison);
    viewer.append(...controls);
    viewer.showModal();
    updateCamera();
    upgradePair();
    revealCurrent();
    slider.focus({ preventScroll: true });
  }
});
viewer.addEventListener("click", event => {
  if (event.target === viewer || event.target === viewport) viewer.close();
});
viewer.addEventListener("close", () => {
  viewer.classList.remove("zoomed");
  layers.style.removeProperty("--pan");
  upgrading = null;
  gallery.append(comparison, ...controls);
  gallery.style.height = "";
  revealCurrent();
  expand.focus({ preventScroll: true });
});
