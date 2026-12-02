/* AI-F-1004 — interface behaviour: theme, navigation, search, progress.
   No framework, no build step. Everything degrades to plain links. */
(function () {
  "use strict";

  var docEl = document.documentElement;

  /* ---------------------------------------------------------------- theme */
  function setTheme(name) {
    docEl.dataset.theme = name;
    try { localStorage.setItem("theme", name); } catch (e) {}
  }
  var themeBtn = document.querySelector(".theme-btn");
  if (themeBtn) {
    themeBtn.addEventListener("click", function () {
      setTheme(docEl.dataset.theme === "dark" ? "light" : "dark");
    });
  }
  if (!docEl.dataset.theme) {
    var prefersDark = window.matchMedia && window.matchMedia("(prefers-color-scheme: dark)").matches;
    docEl.dataset.theme = prefersDark ? "dark" : "light";
  }

  /* ---------------------------------------------------------------- mobile nav */
  var menuBtn = document.querySelector(".menu-btn");
  if (menuBtn) {
    menuBtn.addEventListener("click", function () {
      var open = document.body.classList.toggle("nav-open");
      menuBtn.setAttribute("aria-expanded", String(open));
    });
    document.addEventListener("keydown", function (e) {
      if (e.key === "Escape") {
        document.body.classList.remove("nav-open");
        menuBtn.setAttribute("aria-expanded", "false");
      }
    });
  }

  /* ---------------------------------------------------------------- copy buttons */
  document.addEventListener("click", function (e) {
    var btn = e.target.closest("[data-copy]");
    if (!btn) return;
    var fig = document.getElementById(btn.dataset.copy);
    var code = fig && fig.querySelector("pre.code code");
    if (!code) return;
    navigator.clipboard.writeText(code.innerText).then(function () {
      var old = btn.textContent;
      btn.textContent = "Copied";
      setTimeout(function () { btn.textContent = old; }, 1400);
    });
  });

  /* ---------------------------------------------------------------- search */
  var input = document.getElementById("search");
  var panel = document.getElementById("results");
  var index = null;
  var active = -1;

  function loadIndex() {
    if (index) return Promise.resolve(index);
    var base = document.querySelector("link[rel=stylesheet]").getAttribute("href").replace("static/css/site.css", "");
    return fetch(base + "static/search-index.json")
      .then(function (r) { return r.json(); })
      .then(function (data) { index = data; return data; });
  }

  function escapeRe(s) { return s.replace(/[.*+?^${}()|[\]\\]/g, "\\$&"); }

  function score(item, terms) {
    var hay = (item.t + " " + item.o + " " + item.s + " " + item.mt + " " + item.x).toLowerCase();
    var total = 0;
    for (var i = 0; i < terms.length; i++) {
      if (hay.indexOf(terms[i]) === -1) return 0;
      if (item.t.toLowerCase().indexOf(terms[i]) === 0) total += 12;
      else if (item.t.toLowerCase().indexOf(terms[i]) > -1) total += 6;
      else if (item.s.toLowerCase().indexOf(terms[i]) > -1) total += 3;
      total += 1;
    }
    return total;
  }

  function render(items, terms) {
    if (!items.length) {
      panel.innerHTML = '<p class="empty">Nothing matched. Try “pointer”, “AVL” or “merge sort”.</p>';
      panel.hidden = false;
      return;
    }
    var re = new RegExp("(" + terms.map(escapeRe).join("|") + ")", "ig");
    panel.innerHTML = items.slice(0, 9).map(function (it, i) {
      var title = it.t.replace(re, "<mark>$1</mark>");
      return '<a href="' + basePrefix() + it.u + '" role="option" id="r' + i + '">' +
        '<span class="r-order">' + it.o + ' · Module ' + it.m + '</span>' +
        '<span class="r-title">' + title + '</span>' +
        '<span class="r-sub">' + it.mt + "</span></a>";
    }).join("");
    panel.hidden = false;
    active = -1;
  }

  function basePrefix() {
    return document.querySelector("link[rel=stylesheet]").getAttribute("href").replace("static/css/site.css", "");
  }

  if (input && panel) {
    var timer = null;
    input.addEventListener("input", function () {
      clearTimeout(timer);
      var q = input.value.trim().toLowerCase();
      if (q.length < 2) { panel.hidden = true; return; }
      timer = setTimeout(function () {
        loadIndex().then(function (data) {
          var terms = q.split(/\s+/).filter(Boolean);
          var hits = data
            .map(function (it) { return { it: it, s: score(it, terms) }; })
            .filter(function (r) { return r.s > 0; })
            .sort(function (a, b) { return b.s - a.s; })
            .map(function (r) { return r.it; });
          render(hits, terms);
        });
      }, 90);
    });

    input.addEventListener("keydown", function (e) {
      var links = panel.querySelectorAll("a");
      if (e.key === "ArrowDown" && links.length) {
        e.preventDefault(); active = Math.min(active + 1, links.length - 1);
        links.forEach(function (l, i) { l.setAttribute("aria-selected", i === active ? "true" : "false"); });
        links[active].scrollIntoView({ block: "nearest" });
      } else if (e.key === "ArrowUp" && links.length) {
        e.preventDefault(); active = Math.max(active - 1, 0);
        links.forEach(function (l, i) { l.setAttribute("aria-selected", i === active ? "true" : "false"); });
      } else if (e.key === "Enter" && active > -1 && links[active]) {
        window.location.href = links[active].href;
      } else if (e.key === "Escape") {
        panel.hidden = true; input.blur();
      }
    });

    document.addEventListener("click", function (e) {
      if (!e.target.closest(".search-wrap")) panel.hidden = true;
    });

    document.addEventListener("keydown", function (e) {
      var tag = (e.target.tagName || "").toLowerCase();
      if (e.key === "/" && tag !== "input" && tag !== "textarea") {
        e.preventDefault(); input.focus();
      }
    });
  }

  /* ---------------------------------------------------------------- progress */
  var KEY = "aif1004.studied";
  var RECENT = "aif1004.recent";

  function read(key, fallback) {
    try { return JSON.parse(localStorage.getItem(key)) || fallback; } catch (e) { return fallback; }
  }
  function save(key, value) {
    try { localStorage.setItem(key, JSON.stringify(value)); } catch (e) {}
  }

  var markBtn = document.getElementById("mark-studied");
  if (markBtn) {
    var slug = markBtn.dataset.slug;
    var studied = read(KEY, []);
    var stateEl = document.getElementById("mark-state");

    function paint() {
      var done = studied.indexOf(slug) > -1;
      markBtn.textContent = done ? "Studied ✓" : "Mark as studied";
      markBtn.classList.toggle("btn-primary", !done);
      stateEl.textContent = done ? "Saved in this browser." : "";
    }
    paint();

    markBtn.addEventListener("click", function () {
      var i = studied.indexOf(slug);
      if (i > -1) studied.splice(i, 1); else studied.push(slug);
      save(KEY, studied);
      paint();

      var recent = read(RECENT, []);
      recent = recent.filter(function (r) { return r.slug !== slug; });
      recent.unshift({ slug: slug, title: markBtn.dataset.title, url: markBtn.dataset.url });
      save(RECENT, recent.slice(0, 6));
    });

    var recentNow = read(RECENT, []);
    recentNow = recentNow.filter(function (r) { return r.slug !== slug; });
    recentNow.unshift({ slug: slug, title: markBtn.dataset.title, url: markBtn.dataset.url });
    save(RECENT, recentNow.slice(0, 6));
  }

  var panelEl = document.getElementById("progress-panel");
  if (panelEl) {
    var total = parseInt(panelEl.dataset.total, 10) || 0;
    var done = read(KEY, []);
    var pct = total ? Math.round(done.length / total * 100) : 0;
    var txt = document.getElementById("progress-text");
    var fill = document.getElementById("progress-fill");
    if (txt) txt.textContent = done.length
      ? done.length + " of " + total + " topics marked as studied (" + pct + "%)."
      : "Nothing marked yet — open a topic and press “Mark as studied”.";
    if (fill) fill.style.width = pct + "%";

    var list = document.getElementById("recent");
    var recent = read(RECENT, []);
    if (list && recent.length) {
      list.innerHTML = recent.map(function (r) {
        return '<li><a href="' + basePrefix() + r.url + '">' + r.title + "</a></li>";
      }).join("");
    }
  }
})();
