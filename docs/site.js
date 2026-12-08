// the page colour (remembered), the little clock, the highlighted nav entry and the screenshot strip buttons
(function () {
  var root = document.documentElement;
  var sw = document.querySelectorAll('.swatches button');
  function pick(c) {
    root.dataset.c = c;
    sw.forEach(function (b) { b.setAttribute('aria-checked', String(b.dataset.c === c)); });
    try { localStorage.setItem('fs-colour', c); } catch (e) {}
  }
  var saved = null;
  try { saved = localStorage.getItem('fs-colour'); } catch (e) {}
  if (saved && document.querySelector('.swatches button[data-c="' + saved + '"]')) pick(saved);
  sw.forEach(function (b) { b.addEventListener('click', function () { pick(b.dataset.c); }); });

  var clk = document.getElementById('clk'), day = document.getElementById('day');
  function tick() {
    var d = new Date();
    clk.textContent = d.toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
    day.textContent = d.toLocaleDateString([], { weekday: 'long', day: 'numeric', month: 'long' });
  }
  tick();
  setInterval(tick, 15000);

  var links = {};
  document.querySelectorAll('.side nav a').forEach(function (a) { links[a.getAttribute('href').slice(1)] = a; });
  var spy = new IntersectionObserver(function (es) {
    es.forEach(function (e) {
      if (!e.isIntersecting) return;
      Object.keys(links).forEach(function (k) { var on = k === e.target.id; links[k].classList.toggle('on', on); if (on) links[k].setAttribute('aria-current', 'true'); else links[k].removeAttribute('aria-current'); });
    });
  }, { rootMargin: '-35% 0px -60% 0px' });
  document.querySelectorAll('main section[id]').forEach(function (s) { spy.observe(s); });

  var strip = document.getElementById('strip');
  document.querySelectorAll('.strip-ctl button').forEach(function (b) {
    b.addEventListener('click', function () {
      var rm = window.matchMedia('(prefers-reduced-motion: reduce)').matches;
      strip.scrollBy({ left: Number(b.dataset.d) * strip.clientWidth * 0.8, behavior: rm ? 'auto' : 'smooth' });
    });
  });
})();
