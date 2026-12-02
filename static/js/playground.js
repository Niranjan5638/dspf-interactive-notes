/* AI-F-1004 — C playground.
   Compiles and runs real C in a Web Worker with Clang/LLD compiled to WebAssembly
   (YoWASP), writing wasm32-wasi. No server, no secrets, no filesystem. The toolchain
   downloads once (~23 MB) and is then cached by the browser. */
(function () {
  "use strict";

  var editor = document.getElementById("pg-code");
  if (!editor) return;

  var out = document.getElementById("pg-out");
  var status = document.getElementById("pg-status");
  var runBtn = document.getElementById("pg-run");
  var stopBtn = document.getElementById("pg-stop");
  var resetBtn = document.getElementById("pg-reset");
  var stdinEl = document.getElementById("pg-stdin");
  var worker = null, running = false, timer = null;
  var initial = editor.value;

  function setStatus(text, kind) {
    status.textContent = text;
    status.className = "pg-status" + (kind ? " " + kind : "");
  }

  function write(stream, text) {
    var span = document.createElement("span");
    span.className = "pg-" + (stream === "stderr" ? "err" : "out");
    span.textContent = text;
    out.appendChild(span);
    out.scrollTop = out.scrollHeight;
  }

  function stop() {
    if (worker) { worker.terminate(); worker = null; }
    if (timer) { clearTimeout(timer); timer = null; }
    running = false;
    runBtn.disabled = false;
    stopBtn.disabled = true;
  }

  function run() {
    if (running) return;
    out.textContent = "";
    running = true;
    runBtn.disabled = true;
    stopBtn.disabled = false;
    setStatus("starting the compiler…", "busy");

    try {
      worker = new Worker(new URL("vendor/clang-worker.mjs", document.currentScript.src), { type: "module" });
    } catch (e) {
      // document.currentScript is null inside an async callback; fall back to a resolved path
      worker = new Worker("../../static/js/vendor/clang-worker.mjs", { type: "module" });
    }

    worker.onmessage = function (ev) {
      var d = ev.data || {};
      if (d.type === "status") {
        if (d.status === "loading") setStatus("downloading the compiler (~23 MB, once)…", "busy");
        else if (d.status === "busy") setStatus("compiling…", "busy");
        else if (d.status === "ready") {
          setStatus("running…", "busy");
          if (timer) clearTimeout(timer);
          timer = setTimeout(function () {
            write("stderr", "\n[time limit reached — the program was stopped]\n");
            stop();
            setStatus("stopped after 5 seconds", "warn");
          }, 5000);
        }
      } else if (d.type === "output") {
        write(d.stream, d.text);
      } else if (d.type === "done") {
        if (timer) { clearTimeout(timer); timer = null; }
        setStatus(d.exitCode === 0 ? "finished, exit code 0" : "finished, exit code " + d.exitCode,
                  d.exitCode === 0 ? "ok" : "warn");
        stop();
      }
    };

    worker.onerror = function (e) {
      write("stderr", "Compiler failed to start: " + (e.message || "unknown error") +
        "\nThis page needs a network connection for the first run, and a browser with WebAssembly and module workers.\n");
      setStatus("compiler unavailable", "warn");
      stop();
    };

    worker.postMessage({
      type: "run",
      language: "c",
      standard: "c17",
      code: editor.value,
      stdin: stdinEl ? stdinEl.value : ""
    });
  }

  runBtn.addEventListener("click", run);
  stopBtn.addEventListener("click", stop);
  if (resetBtn) resetBtn.addEventListener("click", function () {
    editor.value = initial;
    out.textContent = "";
    setStatus("reset", "");
  });
  editor.addEventListener("keydown", function (e) {
    if (e.key === "Tab") {
      e.preventDefault();
      var s = editor.selectionStart;
      editor.value = editor.value.slice(0, s) + "    " + editor.value.slice(editor.selectionEnd);
      editor.selectionStart = editor.selectionEnd = s + 4;
    }
    if ((e.ctrlKey || e.metaKey) && e.key === "Enter") { e.preventDefault(); run(); }
  });
  setStatus("ready — press Run (Ctrl+Enter)", "");
})();
