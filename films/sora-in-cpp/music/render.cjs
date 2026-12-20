#!/usr/bin/env node
'use strict';
// The film and the offline session use this exact synthesis engine.
const fs = require('node:fs');
const path = require('node:path');
const crypto = require('node:crypto');
const {render, helpers} = require('./engine.cjs');

const name = 'the-weight-of-water';
const directory = process.argv[2] || path.join(__dirname, '..', 'out');
if (process.argv.length > 3) {
  console.error('Run node music/render.cjs [output-directory]');
  process.exit(2);
}

function stereo24(mix) {
  const n = 45 * 48000;
  if (mix.length !== 2 || mix.some(ch => ch.length !== n)) throw Error('Expected 45 s in stereo');
  const bytes = n * 6;
  const out = Buffer.alloc(44 + bytes);
  out.write('RIFF'); out.writeUInt32LE(bytes + 36, 4); out.write('WAVEfmt ', 8);
  out.writeUInt32LE(16, 16); out.writeUInt16LE(1, 20); out.writeUInt16LE(2, 22);
  out.writeUInt32LE(48000, 24); out.writeUInt32LE(48000 * 6, 28);
  out.writeUInt16LE(6, 32); out.writeUInt16LE(24, 34);
  out.write('data', 36); out.writeUInt32LE(bytes, 40);
  let offset = 44;
  for (let i = 0; i < n; ++i) for (const channel of mix) {
    const sample = channel[i];
    if (!Number.isFinite(sample) || Math.abs(sample) > 1) throw Error('Check sample ' + i);
    out.writeIntLE(Math.round(sample * 8388607), offset, 3);
    offset += 3;
  }
  return out;
}

const scorePath = path.join(__dirname, name + '.cjs');
const text = file => fs.readFileSync(file, 'utf8');
const score = require(scorePath)(helpers('main'));
const {mix} = render(score, {});
const wav = stereo24(mix);
const browser = text(path.join(__dirname, 'engine.cjs')).split('// Browser entry point\n')[1]
  .split('// Node entry point\n')[0];
const encode = value => JSON.stringify(value).replace(/</g, '\\u003c');
const session = text(path.join(__dirname, 'session.html.in'))
  .replace('/*ENGINE*/', () => encode(browser))
  .replace('/*SCORE*/', () => encode({score:text(scorePath), variant:'main'}));
fs.mkdirSync(directory, {recursive:true});
for (const [ext, data] of [['.wav', wav], ['.html', session]]) {
  const file = path.join(directory, name + ext);
  const tmp = file + '.' + process.pid + '.part';
  fs.writeFileSync(tmp, data, {flag:'wx'});
  fs.renameSync(tmp, file);
  console.log(crypto.createHash('sha256').update(data).digest('hex'), file);
}
