
(() => {
  const year = document.getElementById("year");
  if (year) year.textContent = String(new Date().getFullYear());

  const toggle = document.querySelector(".menu-toggle");
  const menu = document.getElementById("mobile-menu");
  if (toggle && menu) {
    toggle.addEventListener("click", () => {
      const isOpen = toggle.getAttribute("aria-expanded") === "true";
      toggle.setAttribute("aria-expanded", String(!isOpen));
      toggle.setAttribute("aria-label", isOpen ? "Open navigation" : "Close navigation");
      menu.hidden = isOpen;
    });
    menu.querySelectorAll("a").forEach((link) => link.addEventListener("click", () => {
      menu.hidden = true;
      toggle.setAttribute("aria-expanded", "false");
      toggle.setAttribute("aria-label", "Open navigation");
    }));
  }

  const videos = Array.from(document.querySelectorAll(".project-media video"));
  videos.forEach((video) => video.addEventListener("play", () => {
    videos.forEach((other) => {
      if (other !== video && !other.paused) other.pause();
    });
  }));

  // Printer controls: pause the animation or restart the print cycle.
  const lab = document.querySelector(".hero-lab-wrap");
  const stage = document.getElementById("printer-stage");
  const pauseButton = document.getElementById("print-toggle");
  const againButton = document.getElementById("print-again");
  const printStatus = document.getElementById("print-status");

  if (lab && stage && pauseButton && againButton) {
    pauseButton.addEventListener("click", () => {
      const paused = !lab.classList.contains("is-paused");
      lab.classList.toggle("is-paused", paused);
      pauseButton.setAttribute("aria-pressed", String(paused));
      pauseButton.innerHTML = paused
        ? '<span class="control-icon">▶</span> Resume'
        : '<span class="control-icon">Ⅱ</span> Pause';
      if (printStatus) printStatus.textContent = paused ? "PRINT PREVIEW PAUSED" : "PRINTING OLED ENCLOSURE";
    });

    againButton.addEventListener("click", () => {
      lab.classList.remove("is-paused");
      pauseButton.setAttribute("aria-pressed", "false");
      pauseButton.innerHTML = '<span class="control-icon">Ⅱ</span> Pause';
      stage.classList.remove("reprinting");
      void stage.offsetWidth;
      stage.classList.add("reprinting");
      if (printStatus) printStatus.textContent = "RESTARTING PRINT CYCLE";
      window.setTimeout(() => {
        if (printStatus && !lab.classList.contains("is-paused")) {
          printStatus.textContent = "PRINTING OLED ENCLOSURE";
        }
      }, 1200);
    });
  }

  // Let visitors change the expression shown on the OLED demo and printed enclosure.
  const faceScreen = document.getElementById("oled-screen-demo");
  const miniPrintScreen = document.querySelector(".part-screen");
  const expressionButtons = Array.from(document.querySelectorAll("[data-expression]")).filter(
    (element) => element.tagName === "BUTTON"
  );
  expressionButtons.forEach((button) => {
    button.addEventListener("click", () => {
      const expression = button.dataset.expression;
      if (!expression) return;
      if (faceScreen) faceScreen.dataset.expression = expression;
      if (miniPrintScreen) miniPrintScreen.dataset.expression = expression;
      expressionButtons.forEach((candidate) => {
        candidate.setAttribute("aria-pressed", String(candidate === button));
      });
    });
  });

  // Small pointer tilt on the printer panel. It is disabled for touch and reduced-motion users.
  if (stage && window.matchMedia && !window.matchMedia("(prefers-reduced-motion: reduce)").matches) {
    stage.addEventListener("pointermove", (event) => {
      if (event.pointerType !== "mouse") return;
      const bounds = stage.getBoundingClientRect();
      const x = (event.clientX - bounds.left) / bounds.width - 0.5;
      const y = (event.clientY - bounds.top) / bounds.height - 0.5;
      stage.style.setProperty("--tilt-x", (y * -2.2).toFixed(2) + "deg");
      stage.style.setProperty("--tilt-y", (x * 2.8).toFixed(2) + "deg");
    });
    stage.addEventListener("pointerleave", () => {
      stage.style.setProperty("--tilt-x", "0deg");
      stage.style.setProperty("--tilt-y", "0deg");
    });
  }

  // Reveal project cards as they enter view, while leaving them visible if JS/Observer is unavailable.
  const cards = Array.from(document.querySelectorAll("[data-reveal]"));
  const reducedMotion = window.matchMedia && window.matchMedia("(prefers-reduced-motion: reduce)").matches;
  if (cards.length && "IntersectionObserver" in window && !reducedMotion) {
    cards.forEach((card) => card.classList.add("js-reveal"));
    const observer = new IntersectionObserver((entries, activeObserver) => {
      entries.forEach((entry) => {
        if (entry.isIntersecting) {
          entry.target.classList.add("is-visible");
          activeObserver.unobserve(entry.target);
        }
      });
    }, { threshold: 0.12 });
    cards.forEach((card) => observer.observe(card));
  } else {
    cards.forEach((card) => card.classList.add("is-visible"));
  }
})();
