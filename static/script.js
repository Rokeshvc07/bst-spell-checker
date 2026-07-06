(() => {
  const input      = document.getElementById("wordInput");
  const btn        = document.getElementById("checkBtn");
  const termBody   = document.getElementById("terminalBody");
  const statusMsg  = document.getElementById("statusMsg");
  const countChecked   = document.getElementById("countChecked");
  const countCorrect   = document.getElementById("countCorrect");
  const countIncorrect = document.getElementById("countIncorrect");

  let stats = { checked: 0, correct: 0, incorrect: 0 };

  /* ── Helpers ── */
  function setStatus(text, color = "#fff") {
    statusMsg.textContent = text;
    statusMsg.style.color = color;
  }

  function appendLine(promptChar, text, cls, word = "") {
    // Remove blinking cursor from previous last line if present
    const prev = termBody.querySelector(".cursor");
    if (prev) prev.remove();

    const line = document.createElement("div");
    line.className = "term-line";

    const p = document.createElement("span");
    p.className = "term-prompt";
    p.textContent = promptChar;

    const t = document.createElement("span");
    t.className = `term-text ${cls}`;

    if (word) {
      // Highlight the word portion in cyan
      const wordSpan = document.createElement("span");
      wordSpan.className = "term-word";
      wordSpan.textContent = `"${word}"`;
      t.appendChild(document.createTextNode(text.split("«word»")[0]));
      t.appendChild(wordSpan);
      const rest = text.split("«word»")[1] || "";
      if (rest) t.appendChild(document.createTextNode(rest));
    } else {
      t.textContent = text;
    }

    line.appendChild(p);
    line.appendChild(t);
    termBody.appendChild(line);

    // Scroll to bottom
    termBody.scrollTop = termBody.scrollHeight;
  }

  function addCursor() {
    const cursor = document.createElement("span");
    cursor.className = "cursor";
    termBody.appendChild(cursor);
  }

  function setLoading(on) {
    btn.disabled = on;
    if (on) {
      btn.classList.add("loading");
      btn.querySelector(".btn-text").textContent = "Checking";
    } else {
      btn.classList.remove("loading");
      btn.querySelector(".btn-text").textContent = "Check";
    }
  }

  /* ── Core check function ── */
  async function checkWord() {
    const word = input.value.trim();
    if (!word) {
      input.focus();
      input.classList.add("shake");
      setTimeout(() => input.classList.remove("shake"), 400);
      return;
    }

    setLoading(true);
    setStatus("Checking…");

    appendLine("$", `./spellchecker «word»`, "loading", word);

    try {
      const resp = await fetch("/check", {
        method:  "POST",
        headers: { "Content-Type": "application/json" },
        body:    JSON.stringify({ word }),
      });

      const data = await resp.json();

      if (!resp.ok || data.error) {
        const msg = data.error || "Server error";
        appendLine("✗", `Error: ${msg}`, "error");
        setStatus("Error", "#f14c4c");
      } else {
        stats.checked++;
        countChecked.textContent = stats.checked;

        if (data.result === "CORRECT") {
          stats.correct++;
          countCorrect.textContent = stats.correct;
          appendLine("✓", `✅  «word»  →  CORRECT  —  found in dictionary`, "correct", word);
          setStatus("Correct ✓", "#4ec94e");
        } else {
          stats.incorrect++;
          countIncorrect.textContent = stats.incorrect;
          appendLine("✗", `❌  «word»  →  INCORRECT  —  not in dictionary`, "incorrect", word);
          setStatus("Incorrect ✗", "#f14c4c");
        }
      }
    } catch (err) {
      appendLine("✗", `Network error: ${err.message}`, "error");
      setStatus("Network error", "#f14c4c");
    } finally {
      setLoading(false);
      addCursor();
      input.value = "";
      input.focus();
    }
  }

  /* ── Event Listeners ── */
  btn.addEventListener("click", checkWord);

  input.addEventListener("keydown", (e) => {
    if (e.key === "Enter") checkWord();
  });

  // Clear status on typing
  input.addEventListener("input", () => {
    if (statusMsg.textContent !== "Ready") {
      setStatus("Ready");
    }
  });

  /* ── Init ── */
  input.focus();
  addCursor();
})();