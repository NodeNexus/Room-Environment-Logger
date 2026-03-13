// RoomEnvironmentLogger.ino: five samples, one averaged row. A missing sensor leaves its column empty.
const SAMPLE_MS = 2000, SAMPLES = 5;

export default {
  speed: 10,
  note: 'Time runs 10 times faster here, so there is a row every second.',
  controls: [
    { type: 'range', id: 'warmth', label: 'Temperature', min: 5, max: 45, step: 0.5, value: 26, unit: '°C' },
    { type: 'range', id: 'damp', label: 'Humidity', min: 10, max: 100, value: 55, unit: '%' },
    { type: 'range', id: 'light', label: 'Light', min: 0, max: 100, value: 62, unit: '%' },
    { type: 'range', id: 'gas', label: 'Gas level', min: 0, max: 100, value: 18, unit: '%' },
    { type: 'switch', id: 'dht', label: 'Temperature sensor connected', value: true },
  ],
  create: () => ({ samples: [], next: SAMPLE_MS, log: ['uptime_s,temperature_c,humidity_pct,light_pct,gas_pct'] }),
  step(s, c, dt, now) {
    if (now < s.next) return;
    s.next = now + SAMPLE_MS;
    const noise = () => (Math.random() - 0.5) * 0.6;
    s.samples.push([c.dht ? c.warmth + noise() : NaN, c.dht ? c.damp + noise() * 2 : NaN, c.light + noise() * 2, c.gas + noise()]);
    if (s.samples.length < SAMPLES) return;
    const cells = [1, 0, 0, 1].map((digits, i) => {
      const good = s.samples.map((row) => row[i]).filter((value) => !Number.isNaN(value));
      return good.length ? Math.max(0, good.reduce((a, b) => a + b, 0) / good.length).toFixed(digits) : '';
    });
    s.log.push([Math.floor(now / 1000), ...cells].join(','));
    s.samples = [];
  },
  mount(stage, { serial }, s) {
    stage.classList.add('only-serial');
    const print = serial(stage, { title: 'Serial output, saved as CSV by the script' });
    return () => { while (s.log.length) print(s.log.shift()); };
  },
};
