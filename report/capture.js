// Black and white screenshot for the report (needs npm start).
import { shoot } from './shot.js';
const css = ":root{--ink:#111;--soft:#444;--line:#aaa;--page:#fff;--panel:#fff;--main:#222;--bad:#000;--edge:#666;--on:#fff;--focus:#000;color-scheme:light}html{filter:grayscale(1)}section{border:1px solid #999}.sum{border:0}.run{fill:#fff;stroke:#000}.lock{fill:#888;stroke:#000}.wait{fill:#111}.ready{fill:#ddd}.k1{--c:#fff}.k1::before{outline:1px solid #000}.k2{--c:#888}.k3{--c:#111}.k4{--c:#ddd}.due{stroke:#000}";
await shoot([{ file: 'report/figures/tool.png', url: 'http://127.0.0.1:4409/', width: 1240, height: 830, scale: 2, prepare: `document.head.insertAdjacentHTML('beforeend', '<style>' + ${JSON.stringify(css)} + '</style>');;new Promise((r) => setTimeout(r, 700))` }]);
