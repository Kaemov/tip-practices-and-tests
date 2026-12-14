process.env.TIP_LIST_FORMAT = 'array';
process.argv[2] ??= "5510";
await import("./server.mjs");
