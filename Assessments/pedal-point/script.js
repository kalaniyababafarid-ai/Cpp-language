// =============================================================
// Pedal Point — Interactive Rate Calculator & Lightbox Modal
// Pricing rules mirror program/rentals.cpp exactly.
// =============================================================

(function () {
  "use strict";

  const BIKE_RULES = {
    city: {
      label: "City Bike",
      rate: 150,
      deposit: 500,
      maxDays: 7,
      lateFeePerDay: 300,
    },
    geared: {
      label: "Geared Bike",
      rate: 250,
      deposit: 1000,
      maxDays: 10,
      lateFeePerDay: 400,
    },
    kids: {
      label: "Kids Bike",
      rate: 100,
      deposit: 300,
      maxDays: 7,
      lateFeePerDay: 150,
    },
  };

  function formatRs(amount) {
    return "Rs. " + amount.toFixed(2);
  }

  function updateEstimator() {
    const typeEl = document.getElementById("calcType");
    const daysEl = document.getElementById("calcDays");
    const actualEl = document.getElementById("calcActual");
    const alertEl = document.getElementById("calcAlert");
    const outputEl = document.getElementById("calcOutput");

    if (!typeEl || !daysEl || !actualEl || !alertEl || !outputEl) {
      return;
    }

    const typeKey = typeEl.value;
    const rule = BIKE_RULES[typeKey];
    const days = parseInt(daysEl.value, 10);
    const actual = parseInt(actualEl.value, 10);

    if (isNaN(days) || days < 1) {
      alertEl.textContent = "Please enter at least 1 booked rental day.";
      alertEl.classList.remove("d-none");
      outputEl.classList.add("opacity-50");
      return;
    }

    if (days > rule.maxDays) {
      alertEl.textContent =
        "Rejected: A " +
        rule.label.toLowerCase() +
        " can be rented for at most " +
        rule.maxDays +
        " days.";
      alertEl.classList.remove("d-none");
      outputEl.classList.add("opacity-50");
      return;
    }

    if (isNaN(actual) || actual < 1) {
      alertEl.textContent = "Please enter at least 1 actual return day.";
      alertEl.classList.remove("d-none");
      outputEl.classList.add("opacity-50");
      return;
    }

    alertEl.classList.add("d-none");
    outputEl.classList.remove("opacity-50");

    let charge = days * rule.rate;
    let note = days + " × " + formatRs(rule.rate);

    if (typeKey === "geared" && days >= 5) {
      const base = charge;
      charge = base * 0.9;
      note =
        days +
        " × " +
        formatRs(rule.rate) +
        " = " +
        formatRs(base) +
        ", less 10% discount = " +
        formatRs(charge) +
        ".";
    } else if (typeKey === "kids") {
      const freeDays = Math.floor(days / 3);
      const billedDays = days - freeDays;
      charge = billedDays * rule.rate;
      note =
        days +
        " day(s), " +
        freeDays +
        " free (" +
        billedDays +
        " billed × " +
        formatRs(rule.rate) +
        " = " +
        formatRs(charge) +
        ").";
    } else {
      note += " = " + formatRs(charge) + ".";
    }

    const payNow = charge + rule.deposit;
    const extraDays = Math.max(0, actual - days);
    const lateFee = extraDays * rule.lateFeePerDay;
    const refund = rule.deposit - lateFee;

    if (extraDays > 0) {
      note +=
        " Returned " +
        extraDays +
        " extra day(s) late: " +
        extraDays +
        " × Rs. " +
        rule.lateFeePerDay +
        " = " +
        formatRs(lateFee) +
        " late fee.";
    } else {
      note += " Returned on time (Rs. 0.00 late fee).";
    }

    document.getElementById("outCharge").textContent = formatRs(charge);
    document.getElementById("outPayNow").textContent = formatRs(payNow);
    document.getElementById("outLateFee").textContent = formatRs(lateFee);
    document.getElementById("outRefund").textContent = formatRs(refund);
    document.getElementById("outNote").textContent = note;
  }

  document.addEventListener("DOMContentLoaded", function () {
    const typeEl = document.getElementById("calcType");
    const daysEl = document.getElementById("calcDays");
    const actualEl = document.getElementById("calcActual");

    if (typeEl && daysEl && actualEl) {
      typeEl.addEventListener("change", updateEstimator);
      daysEl.addEventListener("input", updateEstimator);
      actualEl.addEventListener("input", updateEstimator);
      updateEstimator();
    }

    // Preset test buttons
    document.querySelectorAll(".preset-btn").forEach(function (btn) {
      btn.addEventListener("click", function () {
        if (!typeEl || !daysEl || !actualEl) return;
        typeEl.value = btn.dataset.type;
        daysEl.value = btn.dataset.days;
        actualEl.value = btn.dataset.actual;
        updateEstimator();
      });
    });

    // Zoom modal for diagrams and screenshots
    const modalEl = document.getElementById("imageModal");
    if (modalEl && typeof bootstrap !== "undefined") {
      const modal = new bootstrap.Modal(modalEl);
      const modalImg = document.getElementById("modalImage");
      const modalTitle = document.getElementById("imageModalLabel");

      document.querySelectorAll(".pp-zoom-trigger").forEach(function (trigger) {
        trigger.addEventListener("click", function () {
          modalImg.src = trigger.dataset.img;
          modalImg.alt = trigger.dataset.title || "Diagram preview";
          modalTitle.textContent = trigger.dataset.title || "Preview";
          modal.show();
        });
      });
    }

    // Close collapsed mobile navbar when clicking a nav link
    const navCollapse = document.getElementById("navLinks");
    if (navCollapse && typeof bootstrap !== "undefined") {
      navCollapse.querySelectorAll("a.nav-link").forEach(function (link) {
        link.addEventListener("click", function () {
          if (navCollapse.classList.contains("show")) {
            bootstrap.Collapse.getOrCreateInstance(navCollapse).hide();
          }
        });
      });
    }
  });
})();
