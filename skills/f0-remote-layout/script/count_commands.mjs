// Counts the calls of the commands it is given, over the last 30 days.
// history.jsonl holds whole prompts, so nothing read from it is ever printed, an error's text included:
// a name comes out only if it came in as an argument.
import { createReadStream } from "node:fs";
import { join, sep } from "node:path";
import { createInterface } from "node:readline";
import { parseArgs } from "node:util";

const days = 30;

function stop(reason) {
  console.error(reason);
  process.exit(1);
}

function parse(line) {
  try {
    return JSON.parse(line);
  } catch {
    return null;
  }
}

function isPrompt(entry) {
  return typeof entry?.display === "string" && typeof entry.timestamp === "number" && typeof entry.project === "string";
}

const { values, positionals } = parseArgs({ options: { project: { type: "string" } }, allowPositionals: true });
const [config, ...names] = positionals;

if (!config || names.length === 0) {
  stop("usage: count_commands.mjs [--project <path>] <config directory> <command>...");
}

const since = Date.now() - days * 24 * 60 * 60 * 1000;
const calls = new Map(names.map((name) => [name.replace(/^\//, ""), 0]));
let known = false;

try {
  for await (const line of createInterface({ input: createReadStream(join(config, "history.jsonl")) })) {
    const entry = parse(line);

    if (!isPrompt(entry)) {
      continue;
    }

    known = true;

    const inProject =
      !values.project || entry.project === values.project || entry.project.startsWith(values.project + sep);
    const name = entry.display.match(/^\/(\S+)/)?.[1];

    if (inProject && entry.timestamp >= since && calls.has(name)) {
      calls.set(name, calls.get(name) + 1);
    }
  }
} catch {
  stop("history.jsonl is missing or cannot be read");
}

if (!known) {
  stop("history.jsonl is empty or of another form");
}

for (const [name, count] of [...calls].filter(([, count]) => count > 0).sort((a, b) => b[1] - a[1])) {
  console.log(`${count}\t/${name}`);
}
