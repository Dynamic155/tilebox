# BloodBox 0.2.0 - foundations update

Based on TileBox main commit `13d4e24bbf58bbe03a81cd1dcc63aa2861d5e16f`.

## Branding and workspaces

- Renamed the window, sign-in page, build artifacts, Windows product metadata, and macOS app/DMG to BloodBox.
- Retained the internal `tilebox` Blood module name, legacy settings directory and macOS bundle ID so existing saved routers and themes remain compatible.
- Save split axes/ratios, pane types, discovered menu paths, focus and active workspace per address/port/user. Demo layouts are isolated. Router records, credentials, command input/history/output and temporary zoom state are never serialized.
- Reset all four layouts from the command palette. Layouts with too many nodes, duplicate IDs, invalid ratios/paths or missing references are ignored.
- Atomic settings writes and reduced write frequency during dragging. Undockable tiny tiles can be clicked to expand.

## Reliability and visibility

- Fifteen-second deadlines for finite requests; failed reads retry with exponential backoff (2–30 seconds). Long-running commands remain deliberate streaming operations.
- Reject late replies for expired requests; cancel reads that time out or exceed response limits. Never apply incomplete table snapshots.
- Bounded wire words, sentence bytes, word count, receive buffer and table response size; incrementally decode partial sentences.
- Keep forms locked until all associated write replies arrive. Refused changes require reopening and verifying; an unconfirmed write closes the session with an explicit warning rather than being retried automatically. RouterOS changes are not transactional.
- Persistent connection status strip: connection type, data delay, last reply age, read errors, outstanding requests and pane count.
- Case-insensitive masking of recognised structured credential fields, visual masking in generated text forms, no secret-field suggestions/search, and hidden unlabelled command return values.

## Still experimental

The API transport is **not encrypted**. API-SSL (port 8729) is explicitly rejected rather than pretending to offer TLS. Use a trusted isolated management network or VPN, not the open internet. Blood's current TLS implementation is pre-alpha and unaudited. Visual masking is not native secure-input or memory protection; arbitrary router messages/logs can still contain sensitive text. Use test hardware or CHR before production use.

The GitHub workflow now builds native Windows x64, macOS universal, and Linux x64 versions, and publishes an experimental prerelease with SHA-256 checksums after all three platform jobs pass. The Linux package contains a portable launcher and pinned wgpu-native v29 renderer. The repository's old screenshots are retained as illustrations; they do not show the latest status strip.

## Verification for this update

- Blood 0.0.26 source check passed using package sources from the original locked revision in an isolated local mirror. The committed dependency lock was not changed.
- VM tests: 37 passed, zero failures; 37 tests require native host effects and could not run in the current environment.
- Lint reported seven pre-existing catch-handling warnings and existing advisories. Native build could not start Clang, so the Windows/macOS workflow and live CHR/hardware tests remain required before release.
