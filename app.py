import subprocess
import sys
import os
import re
from flask import Flask, render_template, request, jsonify

app = Flask(__name__)

BASE_DIR = os.path.dirname(os.path.abspath(__file__))

# Auto-select binary for platform
if sys.platform == "win32":
    BINARY = os.path.join(BASE_DIR, "backend", "spellchecker.exe")
else:
    BINARY = os.path.join(BASE_DIR, "backend", "spellchecker")

# Only allow plain alphabetic words (no shell-injection risk)
_WORD_RE = re.compile(r"^[A-Za-z'-]{1,63}$")


@app.route("/")
def index():
    return render_template("index.html")


@app.route("/check", methods=["POST"])
def check():
    data = request.get_json(silent=True)
    if not data or "word" not in data:
        return jsonify({"error": "No word provided."}), 400

    # ── Input sanitization ──────────────────────────────────────
    word = data["word"].strip().lower()
    if not word:
        return jsonify({"error": "Empty word."}), 400
    if not _WORD_RE.match(word):
        return jsonify({"error": "Invalid characters in word."}), 400

    # ── Binary existence check ──────────────────────────────────
    if not os.path.isfile(BINARY):
        return jsonify({
            "error": "Binary not found. Compile with: gcc spellchecker.c -o spellchecker -O2"
        }), 500

    # ── Subprocess call with tight timeout ──────────────────────
    try:
        result = subprocess.run(
            [BINARY, word],
            capture_output=True,
            text=True,
            timeout=2,          # 2 s; balanced BST on 40k words finishes in <200 ms
            cwd=BASE_DIR,
        )

        output = result.stdout.strip()

        if output not in ("CORRECT", "INCORRECT"):
            stderr_hint = result.stderr.strip()
            return jsonify({
                "error": f"Unexpected output: '{output}'. Stderr: {stderr_hint}"
            }), 500

        return jsonify({"word": word, "result": output})

    except subprocess.TimeoutExpired:
        return jsonify({
            "error": "Checker timed out (>2 s). Recompile: gcc spellchecker.c -o spellchecker -O2"
        }), 500

    except FileNotFoundError:
        return jsonify({
            "error": "Binary not executable. Check file permissions or recompile."
        }), 500

    except Exception as exc:
        return jsonify({"error": str(exc)}), 500


if __name__ == "__main__":
    app.run(debug=True)