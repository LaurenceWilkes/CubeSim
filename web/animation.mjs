import createSimulation from "./cube.mjs";

const maxScale = 40;       // CSS pixels per world unit
const minViewSpan = 12;    // World units visible along the shorter side
const lineWidth = 2;       // CSS pixels
const stepsPerSecond = 60; // Physics updates per second 
const maxFrameTime = 0.1;  // Seconds to catch up after a delay

const pink = "#ff74a6",   orange = "#ff8720", green = "#43d755";
const yellow = "#f9ff00", blue = "#36a6ff",   lilac = "#c19aff";

// Two opposite faces, then the edges joining them.
const edges = [
  [0, 1, pink],   [1, 3, yellow], [3, 2, pink],   [2, 0, yellow],
  [4, 5, orange], [5, 7, green],  [7, 6, orange], [6, 4, green],
  [0, 4, blue],   [1, 5, blue],   [2, 6, lilac],  [3, 7, lilac]
];

const sim = await createSimulation();
const page = document.documentElement;
const canvas = document.querySelector("#cube");
const ctx = canvas.getContext("2d");
const button = document.querySelector("#toggle");

let pageWidth, pageHeight, scale, frameId;

function resize() {
  // Exclude the old canvas so the document can shrink.
  const wasHidden = canvas.hidden;
  canvas.hidden = true;
  pageWidth = page.scrollWidth;
  pageHeight = page.scrollHeight;
  const shortSide = Math.min(page.clientWidth, page.clientHeight);
  scale = Math.min(maxScale, shortSide / minViewSpan);
  sim._setBounds(pageWidth / scale, pageHeight / scale);

  const dpr = window.devicePixelRatio || 1;
  canvas.style.width = pageWidth + "px";
  canvas.style.height = pageHeight + "px";
  canvas.width = Math.round(pageWidth * dpr);
  canvas.height = Math.round(pageHeight * dpr);
  ctx.setTransform(dpr, 0, 0, dpr, 0, 0);
  ctx.lineWidth = lineWidth;
  canvas.hidden = wasHidden;
}

function draw() {
  const ptr = sim._vertices();
  const v = new Float64Array(sim.HEAPF64.buffer, ptr, 8 * 3);
  const x = i => v[3 * i] * scale;
  const y = i => pageHeight - v[3 * i + 2] * scale;
  const depth = ([a, b]) => v[3 * a + 1] + v[3 * b + 1];
  edges.sort((a, b) => depth(b) - depth(a));

  ctx.clearRect(0, 0, pageWidth, pageHeight);
  for (const [a, b, colour] of edges) {
    ctx.strokeStyle = colour;
    ctx.beginPath();
    ctx.moveTo(x(a), y(a));
    ctx.lineTo(x(b), y(b));
    ctx.stroke();
  }
}

function start() {
  sim._startCube(
    (window.scrollX + page.clientWidth / 2) / scale,
    (pageHeight - window.scrollY - page.clientHeight / 2) / scale
  );

  const stepInterval = 1 / stepsPerSecond;
  let previous = performance.now();
  let accumulator = 0;

  function frame(now) {
    accumulator += Math.min((now - previous) / 1000, maxFrameTime);
    previous = now;

    while (accumulator >= stepInterval) {
      sim._cubeStep();
      accumulator -= stepInterval;
    }

    draw();
    frameId = requestAnimationFrame(frame);
  }

  frame(previous);
}

function toggle() {
  const show = canvas.hidden;
  canvas.hidden = !show;
  button.textContent = show ? "Hide cube" : "Show cube";
  button.setAttribute("aria-pressed", String(show));

  if (show) start();
  else cancelAnimationFrame(frameId);
}

window.addEventListener("resize", resize);
new ResizeObserver(resize).observe(document.body);
resize();

button.addEventListener("click", toggle);
button.disabled = false;
