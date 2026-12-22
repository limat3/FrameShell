// the little clock, the highlighted nav entry, the theme picker and the two clips
(function () {
  var still = window.matchMedia('(prefers-reduced-motion: reduce)').matches;

  var clk = document.getElementById('clk');
  function tick() { clk.textContent = new Date().toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' }); }
  tick();
  setInterval(tick, 15000);

  var links = document.querySelectorAll('.bar nav a');
  var spy = new IntersectionObserver(function (es) {
    es.forEach(function (e) {
      if (!e.isIntersecting) return;
      links.forEach(function (a) {
        var on = a.getAttribute('href') === '#' + e.target.id;
        a.classList.toggle('on', on);
        if (on) a.setAttribute('aria-current', 'true'); else a.removeAttribute('aria-current');
      });
    });
  }, { rootMargin: '-35% 0px -60% 0px' });
  document.querySelectorAll('main > section[id]').forEach(function (s) { spy.observe(s); });

  var screen = document.querySelector('.screen'), picks = document.querySelectorAll('.picks button'), want = 'amoled';
  picks.forEach(function (b) {
    b.addEventListener('click', function () {
      var t = want = b.dataset.t, img = new Image(1600, 1000);
      picks.forEach(function (o) { o.setAttribute('aria-pressed', String(o === b)); });
      img.alt = 'A desktop in the ' + b.textContent + ' theme.';
      img.className = 'in';
      img.src = 'img/theme-' + t + '.webp';
      // decoded first, so the fade never shows a half-loaded picture; a later click wins
      img.decode().then(function () {
        if (want !== t) return;
        screen.appendChild(img);
        setTimeout(function () { while (screen.firstElementChild !== img && screen.contains(img)) screen.firstElementChild.remove(); }, 600);
      }, function () {});
    });
  });

  // clips play while they are in view; the button stops them for good
  document.querySelectorAll('.clip video').forEach(function (v) {
    var stop = still, b = document.createElement('button');
    b.type = 'button';
    v.controls = false;
    function label() { b.textContent = stop ? 'Play the clip' : 'Pause the clip'; }
    function play() { var p = v.play(); if (p) p.catch(function () { stop = true; label(); }); }
    label();
    b.addEventListener('click', function () { stop = !stop; label(); if (stop) v.pause(); else play(); });
    v.parentNode.appendChild(b);
    new IntersectionObserver(function (es) { if (es[es.length - 1].isIntersecting) { if (!stop) play(); } else v.pause(); }, { threshold: 0.3 }).observe(v);
  });
})();
