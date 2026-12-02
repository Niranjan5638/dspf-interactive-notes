/* AI-F-1004 — interactive visualisers.
   Each widget is self-contained: it reads its own container, owns its state, and
   draws with DOM/SVG. No framework, no dependencies. */
(function () {
  "use strict";

  var reduce = window.matchMedia && window.matchMedia("(prefers-reduced-motion: reduce)").matches;

  function el(tag, cls, text) {
    var n = document.createElement(tag);
    if (cls) n.className = cls;
    if (text !== undefined) n.textContent = text;
    return n;
  }
  function $(sel, root) { return (root || document).querySelector(sel); }

  /* ------------------------------------------------------------------ stack / queue */
  function initStackQueue() {
    var root = $("#viz-stack");
    if (!root) return;

    var state = { mode: "stack", items: [], cap: 8, log: [] };
    var canvas = $("#sq-canvas", root);
    var logEl = $("#sq-log", root);
    var input = $("#sq-input", root);

    function draw() {
      canvas.innerHTML = "";
      var wrap = el("div", "sq-row");
      for (var i = state.cap - 1; i >= 0; i--) {
        var cell = el("div", "sq-cell" + (state.items[i] !== undefined ? " filled" : ""));
        cell.appendChild(el("span", "sq-val", state.items[i] !== undefined ? String(state.items[i]) : ""));
        if (i === state.items.length - 1 && state.items.length) cell.classList.add("is-top");
        cell.appendChild(el("span", "sq-idx", String(i)));
        wrap.appendChild(cell);
      }
      canvas.appendChild(wrap);
      var info = el("p", "viz-note",
        state.mode === "stack"
          ? "LIFO: push and pop at the top (index " + (state.items.length - 1) + ")."
          : "FIFO: enqueue at the rear, dequeue at the front.");
      canvas.appendChild(info);
    }

    function say(msg, kind) {
      var line = el("li", kind ? "log-" + kind : "", msg);
      logEl.insertBefore(line, logEl.firstChild);
      while (logEl.children.length > 8) logEl.removeChild(logEl.lastChild);
    }

    function push(v) {
      if (state.items.length >= state.cap) { say("overflow — the array is full", "warn"); return; }
      state.items.push(v); say("push " + v); draw();
    }
    function pop() {
      if (!state.items.length) { say("underflow — nothing to remove", "warn"); return; }
      var v = state.items.pop(); say("pop → " + v); draw();
    }
    function enqueue(v) {
      if (state.items.length >= state.cap) { say("overflow — queue full", "warn"); return; }
      state.items.push(v); say("enqueue " + v + " at the rear"); draw();
    }
    function dequeue() {
      if (!state.items.length) { say("underflow — queue empty", "warn"); return; }
      var v = state.items.shift(); say("dequeue → " + v + " from the front"); draw();
    }

    $("#sq-push", root).addEventListener("click", function () {
      var v = parseInt(input.value, 10);
      if (isNaN(v)) v = Math.floor(Math.random() * 90) + 10;
      (state.mode === "stack" ? push : enqueue)(v);
      input.value = "";
    });
    $("#sq-pop", root).addEventListener("click", function () {
      (state.mode === "stack" ? pop : dequeue)();
    });
    $("#sq-peek", root).addEventListener("click", function () {
      if (!state.items.length) { say("empty — nothing to peek", "warn"); return; }
      var i = state.mode === "stack" ? state.items.length - 1 : 0;
      say("peek → " + state.items[i]);
    });
    root.querySelectorAll("[data-mode]").forEach(function (b) {
      b.addEventListener("click", function () {
        state.mode = b.dataset.mode;
        state.items = [];
        root.querySelectorAll("[data-mode]").forEach(function (x) {
          x.classList.toggle("is-on", x === b);
        });
        say("switched to " + state.mode);
        draw();
      });
    });
    draw();
  }

  /* ------------------------------------------------------------------ sorting */
  function sortSteps(name, input) {
    var a = input.slice(), steps = [];
    function snap(note, hi) {
      steps.push({ a: a.slice(), note: note, hi: hi || [] });
    }
    var i, j, k;
    if (name === "bubble") {
      for (i = 0; i < a.length - 1; i++) {
        var swapped = false;
        for (j = 0; j < a.length - 1 - i; j++) {
          snap("compare a[" + j + "]=" + a[j] + " with a[" + (j + 1) + "]=" + a[j + 1], [j, j + 1]);
          if (a[j] > a[j + 1]) {
            var t = a[j]; a[j] = a[j + 1]; a[j + 1] = t; swapped = true;
            snap("swap → " + a[j] + ", " + a[j + 1], [j, j + 1]);
          }
        }
        if (!swapped) { snap("no swaps in this pass — already sorted"); break; }
      }
    } else if (name === "selection") {
      for (i = 0; i < a.length - 1; i++) {
        var min = i;
        for (j = i + 1; j < a.length; j++) {
          snap("scan for the smallest: a[" + j + "]=" + a[j] + " vs current min " + a[min], [min, j]);
          if (a[j] < a[min]) min = j;
        }
        if (min !== i) {
          var s = a[i]; a[i] = a[min]; a[min] = s;
          snap("place " + a[i] + " at position " + i, [i, min]);
        } else snap("position " + i + " already holds the minimum", [i]);
      }
    } else if (name === "insertion") {
      for (i = 1; i < a.length; i++) {
        var key = a[i], p = i - 1;
        snap("take key " + key + " from position " + i, [i]);
        while (p >= 0 && a[p] > key) { a[p + 1] = a[p]; p--; snap("shift " + a[p + 1] + " right", [p + 1]); }
        a[p + 1] = key;
        snap("insert " + key + " at position " + (p + 1), [p + 1]);
      }
    } else if (name === "merge") {
      (function ms(lo, hi) {
        if (hi - lo < 2) return;
        var mid = lo + Math.floor((hi - lo) / 2);
        ms(lo, mid); ms(mid, hi);
        var tmp = [], p = lo, q = mid;
        while (p < mid && q < hi) {
          snap("merge: compare " + a[p] + " with " + a[q], [p, q]);
          tmp.push(a[p] <= a[q] ? a[p++] : a[q++]);
        }
        while (p < mid) tmp.push(a[p++]);
        while (q < hi) tmp.push(a[q++]);
        for (k = 0; k < tmp.length; k++) a[lo + k] = tmp[k];
        snap("merged [" + lo + ", " + hi + ")");
      })(0, a.length);
    } else if (name === "quick") {
      (function qs(lo, hi) {
        if (hi - lo < 2) return;
        var pivot = a[hi - 1], i2 = lo;
        snap("partition [" + lo + ", " + hi + ") around pivot " + pivot, [hi - 1]);
        for (j = lo; j < hi - 1; j++) {
          snap("compare " + a[j] + " with pivot " + pivot, [j, hi - 1]);
          if (a[j] < pivot) {
            var t2 = a[i2]; a[i2] = a[j]; a[j] = t2;
            if (i2 !== j) snap("move " + a[i2] + " left of the pivot", [i2, j]);
            i2++;
          }
        }
        var t3 = a[i2]; a[i2] = a[hi - 1]; a[hi - 1] = t3;
        snap("pivot " + pivot + " settled at index " + i2, [i2]);
        qs(lo, i2); qs(i2 + 1, hi);
      })(0, a.length);
    }
    snap("sorted");
    return steps;
  }

  function initSorting() {
    var root = $("#viz-sort");
    if (!root) return;
    var algo = "bubble", base = [5, 2, 9, 1, 7, 3, 8, 4], steps = [], at = 0, timer = null;
    var bars = $("#sort-bars", root), note = $("#sort-note", root), stat = $("#sort-stat", root);

    function render() {
      var s = steps[at] || { a: base, note: "", hi: [] };
      bars.innerHTML = "";
      var max = Math.max.apply(null, s.a);
      s.a.forEach(function (v, i) {
        var b = el("div", "bar" + (s.hi.indexOf(i) > -1 ? " hot" : ""));
        b.style.height = (12 + (v / max) * 88) + "%";
        b.appendChild(el("span", "bar-val", String(v)));
        b.appendChild(el("span", "bar-idx", String(i)));
        bars.appendChild(b);
      });
      note.textContent = s.note;
      stat.textContent = "step " + at + " of " + (steps.length - 1);
    }
    function reset() {
      clearInterval(timer); timer = null;
      steps = sortSteps(algo, base);
      at = 0; render();
    }
    function play() {
      if (timer) return;
      timer = setInterval(function () {
        if (at >= steps.length - 1) { clearInterval(timer); timer = null; return; }
        at++; render();
      }, reduce ? 60 : 550);
    }
    function pause() { clearInterval(timer); timer = null; }

    root.querySelectorAll("[data-algo]").forEach(function (b) {
      b.addEventListener("click", function () {
        algo = b.dataset.algo;
        root.querySelectorAll("[data-algo]").forEach(function (x) { x.classList.toggle("is-on", x === b); });
        reset();
      });
    });
    $("#sort-play", root).addEventListener("click", play);
    $("#sort-pause", root).addEventListener("click", pause);
    $("#sort-next", root).addEventListener("click", function () { pause(); if (at < steps.length - 1) { at++; render(); } });
    $("#sort-prev", root).addEventListener("click", function () { pause(); if (at > 0) { at--; render(); } });
    $("#sort-reset", root).addEventListener("click", reset);
    $("#sort-shuffle", root).addEventListener("click", function () {
      base = base.map(function () { return Math.floor(Math.random() * 9) + 1; });
      reset();
    });
    var speed = $("#sort-speed", root);
    if (speed) speed.addEventListener("input", function () { if (timer) { pause(); play(); } });
    reset();
  }

  /* ------------------------------------------------------------------ BST */
  function initBST() {
    var root = $("#viz-bst");
    if (!root) return;
    var tree = null, svg = $("#bst-svg", root), log = $("#bst-log", root);

    function insert(t, k) {
      if (!t) return { key: k, left: null, right: null };
      if (k < t.key) t.left = insert(t.left, k);
      else if (k > t.key) t.right = insert(t.right, k);
      return t;
    }
    function minNode(t) { while (t && t.left) t = t.left; return t; }
    function remove(t, k) {
      if (!t) return null;
      if (k < t.key) t.left = remove(t.left, k);
      else if (k > t.key) t.right = remove(t.right, k);
      else {
        if (!t.left) return t.right;
        if (!t.right) return t.left;
        var s = minNode(t.right);
        t.key = s.key;
        t.right = remove(t.right, s.key);
      }
      return t;
    }
    function height(t) { return t ? 1 + Math.max(height(t.left), height(t.right)) : 0; }
    function inorder(t, out) { if (!t) return out; inorder(t.left, out); out.push(t.key); inorder(t.right, out); return out; }

    function layout(t) {
      var nodes = [], edges = [], x = 0;
      (function walk(n, depth) {
        if (!n) return;
        walk(n.left, depth + 1);
        n._x = x++; n._y = depth;
        nodes.push(n);
        if (n.left) edges.push([n, n.left]);
        if (n.right) edges.push([n, n.right]);
        walk(n.right, depth + 1);
      })(t, 0);
      return { nodes: nodes, edges: edges };
    }

    function draw(highlight) {
      var L = layout(tree);
      var cols = Math.max(L.nodes.length, 1), depth = height(tree);
      var w = Math.max(560, cols * 54), h = Math.max(160, (depth + 1) * 76);
      svg.setAttribute("viewBox", "0 0 " + w + " " + h);
      svg.setAttribute("width", "100%");
      svg.innerHTML = "";
      var sx = w / (cols + 1), sy = 56;
      function px(n) { return (n._x + 1) * sx; }
      function py(n) { return 30 + n._y * sy; }
      L.edges.forEach(function (e) {
        var l = document.createElementNS("http://www.w3.org/2000/svg", "line");
        l.setAttribute("x1", px(e[0])); l.setAttribute("y1", py(e[0]));
        l.setAttribute("x2", px(e[1])); l.setAttribute("y2", py(e[1]));
        l.setAttribute("class", "bst-edge");
        svg.appendChild(l);
      });
      L.nodes.forEach(function (n) {
        var c = document.createElementNS("http://www.w3.org/2000/svg", "circle");
        c.setAttribute("cx", px(n)); c.setAttribute("cy", py(n)); c.setAttribute("r", 17);
        c.setAttribute("class", "bst-node" + (highlight === n.key ? " hot" : ""));
        svg.appendChild(c);
        var t = document.createElementNS("http://www.w3.org/2000/svg", "text");
        t.setAttribute("x", px(n)); t.setAttribute("y", py(n) + 5);
        t.setAttribute("text-anchor", "middle"); t.setAttribute("class", "bst-label");
        t.textContent = n.key;
        svg.appendChild(t);
      });
      $("#bst-info", root).textContent =
        "height " + depth + "  ·  inorder: " + inorder(tree, []).join(" ") || "empty";
    }
    function say(m) {
      log.insertBefore(el("li", "", m), log.firstChild);
      while (log.children.length > 6) log.removeChild(log.lastChild);
    }

    $("#bst-insert", root).addEventListener("click", function () {
      var v = parseInt($("#bst-input", root).value, 10);
      if (isNaN(v)) return;
      if (tree && inorder(tree, []).indexOf(v) > -1) { say(v + " is already present"); return; }
      tree = insert(tree, v); say("inserted " + v + " as a leaf"); draw(v);
    });
    $("#bst-delete", root).addEventListener("click", function () {
      var v = parseInt($("#bst-input", root).value, 10);
      if (isNaN(v)) return;
      tree = remove(tree, v); say("deleted " + v); draw();
    });
    $("#bst-search", root).addEventListener("click", function () {
      var v = parseInt($("#bst-input", root).value, 10);
      if (isNaN(v)) return;
      var n = tree, path = [];
      while (n && n.key !== v) { path.push(n.key); n = v < n.key ? n.left : n.right; }
      say(n ? "found " + v + " after visiting " + path.concat([v]).join(" → ")
            : v + " not present; visited " + path.join(" → "));
      draw(v);
    });
    $("#bst-random", root).addEventListener("click", function () {
      tree = null;
      [50, 30, 70, 20, 40, 60, 80].forEach(function (k) { tree = insert(tree, k); });
      say("built a balanced example"); draw();
    });
    $("#bst-clear", root).addEventListener("click", function () { tree = null; say("cleared"); draw(); });
    tree = null; [50, 30, 70, 20, 40, 60, 80].forEach(function (k) { tree = insert(tree, k); });
    draw();
  }

  /* ------------------------------------------------------------------ graph traversal */
  var GRAPH = {
    v: ["A", "B", "C", "D", "E", "F"],
    pos: [[80, 60], [250, 40], [430, 70], [150, 210], [330, 230], [500, 190]],
    e: [[0, 1], [0, 3], [1, 2], [1, 4], [2, 5], [3, 4], [4, 5]]
  };

  function initGraph() {
    var root = $("#viz-graph");
    if (!root) return;
    var svg = $("#graph-svg", root), order = $("#graph-order", root), mode = "bfs", at = -1, seq = [];

    function build() {
      var adj = GRAPH.v.map(function () { return []; });
      GRAPH.e.forEach(function (e) { adj[e[0]].push(e[1]); adj[e[1]].push(e[0]); });
      adj.forEach(function (l) { l.sort(); });
      return adj;
    }

    function traverse(kind) {
      var adj = build(), seen = {}, out = [], frontier = [0];
      seen[0] = true;
      while (frontier.length) {
        var u = kind === "bfs" ? frontier.shift() : frontier.pop();
        out.push(u);
        var next = adj[u].filter(function (w) { return !seen[w]; });
        next.forEach(function (w) { seen[w] = true; });
        if (kind === "bfs") frontier = frontier.concat(next);
        else frontier = frontier.concat(next.reverse());
      }
      return out;
    }

    function draw() {
      svg.innerHTML = "";
      var visited = seq.slice(0, at + 1);
      GRAPH.e.forEach(function (e) {
        var l = document.createElementNS("http://www.w3.org/2000/svg", "line");
        l.setAttribute("x1", GRAPH.pos[e[0]][0]); l.setAttribute("y1", GRAPH.pos[e[0]][1]);
        l.setAttribute("x2", GRAPH.pos[e[1]][0]); l.setAttribute("y2", GRAPH.pos[e[1]][1]);
        l.setAttribute("class", "graph-edge");
        svg.appendChild(l);
      });
      GRAPH.v.forEach(function (name, i) {
        var idx = visited.indexOf(i);
        var c = document.createElementNS("http://www.w3.org/2000/svg", "circle");
        c.setAttribute("cx", GRAPH.pos[i][0]); c.setAttribute("cy", GRAPH.pos[i][1]); c.setAttribute("r", 21);
        c.setAttribute("class", "graph-node" + (idx > -1 ? " visited" : ""));
        svg.appendChild(c);
        var t = document.createElementNS("http://www.w3.org/2000/svg", "text");
        t.setAttribute("x", GRAPH.pos[i][0]); t.setAttribute("y", GRAPH.pos[i][1] + 5);
        t.setAttribute("text-anchor", "middle"); t.setAttribute("class", "graph-label");
        t.textContent = name;
        svg.appendChild(t);
        if (idx > -1) {
          var n = document.createElementNS("http://www.w3.org/2000/svg", "text");
          n.setAttribute("x", GRAPH.pos[i][0] + 24); n.setAttribute("y", GRAPH.pos[i][1] - 16);
          n.setAttribute("class", "graph-step"); n.textContent = String(idx + 1);
          svg.appendChild(n);
        }
      });
      order.textContent = visited.map(function (i) { return GRAPH.v[i]; }).join(" → ") || "not started";
    }
    function reset() { seq = traverse(mode); at = -1; draw(); }
    root.querySelectorAll("[data-mode]").forEach(function (b) {
      b.addEventListener("click", function () {
        mode = b.dataset.mode;
        root.querySelectorAll("[data-mode]").forEach(function (x) { x.classList.toggle("is-on", x === b); });
        reset();
      });
    });
    $("#graph-next", root).addEventListener("click", function () { if (at < seq.length - 1) { at++; draw(); } });
    $("#graph-reset", root).addEventListener("click", reset);
    reset();
  }

  /* ------------------------------------------------------------------ hashing */
  function initHash() {
    var root = $("#viz-hash");
    if (!root) return;
    var M = 7, table = [], mode = "chaining", log = $("#hash-log", root), grid = $("#hash-grid", root);

    function clear() { table = []; for (var i = 0; i < M; i++) table.push([]); }
    function draw() {
      grid.innerHTML = "";
      for (var i = 0; i < M; i++) {
        var row = el("div", "hash-row");
        row.appendChild(el("span", "hash-idx", String(i)));
        var cells = el("div", "hash-cells");
        if (table[i].length === 0) cells.appendChild(el("span", "hash-empty", "—"));
        table[i].forEach(function (k, j) {
          var c = el("span", "hash-key", String(k));
          if (mode === "open" && j > 0) c.classList.add("probed");
          cells.appendChild(c);
        });
        row.appendChild(cells);
        grid.appendChild(row);
      }
      $("#hash-load", root).textContent = "load factor α = " +
        (table.reduce(function (s, b) { return s + b.length; }, 0) / M).toFixed(2);
    }
    function insert(v) {
      var h = ((v % M) + M) % M;
      if (mode === "chaining") {
        if (table[h].indexOf(v) > -1) { say(v + " already in bucket " + h); return; }
        table[h].unshift(v);
        say("h(" + v + ") = " + v + " mod " + M + " = " + h + " → head of bucket " + h);
      } else {
        for (var i = 0; i < M; i++) {
          var idx = (h + i) % M;
          if (table[idx].length === 0) {
            table[idx].push(v);
            say("h(" + v + ") = " + h + (i ? ", probed " + i + " step(s) → slot " + idx : " → slot " + idx));
            draw(); return;
          }
        }
        say("table full — insertion failed", "warn");
      }
      draw();
    }
    function say(m, kind) {
      log.insertBefore(el("li", kind ? "log-" + kind : "", m), log.firstChild);
      while (log.children.length > 7) log.removeChild(log.lastChild);
    }
    $("#hash-insert", root).addEventListener("click", function () {
      var v = parseInt($("#hash-input", root).value, 10);
      if (isNaN(v)) return;
      insert(v); $("#hash-input", root).value = "";
    });
    $("#hash-sample", root).addEventListener("click", function () {
      clear(); [10, 22, 31, 4, 15, 28, 17].forEach(insert); draw();
    });
    $("#hash-clear", root).addEventListener("click", function () { clear(); draw(); });
    root.querySelectorAll("[data-hmode]").forEach(function (b) {
      b.addEventListener("click", function () {
        mode = b.dataset.hmode;
        root.querySelectorAll("[data-hmode]").forEach(function (x) { x.classList.toggle("is-on", x === b); });
        clear(); draw();
      });
    });
    clear(); draw();
  }

  document.addEventListener("DOMContentLoaded", function () {
    initStackQueue(); initSorting(); initBST(); initGraph(); initHash();
  });
})();
