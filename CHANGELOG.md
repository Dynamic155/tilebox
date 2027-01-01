# BloodBox v0.8.0: your profile

- Learns which screens you use most on each type of router, and suggests a workspace made from them. Nothing changes until you accept the preview.
- Works out the type of each router: edge, core, access, user router, switch or wireless. Choose another from the router menu, under Your profile.
- Only screen names and how much each is used are kept, on this computer. Learning can be switched off, and cleared.
- Simulated routers learn separately and need only three minutes, so it can be tried safely.
- Fixed: the topology map on Home read the whole route table every 3 seconds. It now asks only for the default routes, which matters on routers with full BGP tables.

---

# BloodBox v0.7.0: redesign

- New Modern look, with the crimson BloodBox theme as the default. Classic is still there under Settings > Interface.
- Devices page: nearby routers and saved ones in one table, with search, filters, Saved, Recent and Groups, and the connection form beside it.
- Title bar with session tabs, connection security and search. On Windows it shares a row with the window buttons.
- Topology drawn as a map, from the router's routes, addresses, interfaces and neighbours.
- Overview with serial number, memory and storage totals, and a traffic chart with a scale and clock times for any interface.
- Interfaces show type, status, rates and a one minute chart. The log shows a level for each line.
- New Operations workspace, and Home has four panes. Layouts that were never changed are updated; changed ones are kept.
- Undo, redo, settings and disconnect are in the menu of the router card, top left.
- Closing a tab disconnects it, unless a change is still waiting for the router.
- Fixed: the traffic monitor lost a line after about two minutes.
- Settings that still had the old default theme, Midnight, move to BloodBox once. Choose Midnight again to keep it.

---

# BloodBox v0.6.0 — Lab Studio preview

- Persistent simulated topology: named routers, virtual switches, drag placement, synthetic links and link/node outage controls.
- Per-node fixture configuration, up to three offline checkpoints, JSON import/export with bounds and validation.
- Node-specific workspace and audit snapshot scopes; open independent simulated nodes in normal session tabs.
- CHR version downloads from the official MikroTik HTTPS endpoint through curl, bounded CRC-checked ZIP extraction and installed QEMU detection.
- Optional separate persistent CHR raw disk and one offline disk checkpoint/restore. Disposable launch remains available.
- macOS startup explicitly reveals the native window and reports window-creation failure; CI checks visible windows on Intel, Apple Silicon and LaunchServices launches.
- Genuine CHR is still a single isolated VM, not attached to the simulated topology; QEMU and RouterOS integration remains experimental.

---

# BloodBox v0.5.0 — Router Lab preview

- Router Lab on the signed-out session screen, with four independent simulated presets: office, branch, clean router and ISP stress fixture.
- Fixtures use the existing in-process RouterOS API simulator; normal panes, workspaces, monitoring and configuration edits work without physical hardware.
- Preset-scoped layout and snapshot data; older demo settings still map to the office preset.
- Experimental genuine CHR launcher: official MikroTik download page, extracted raw image selection by path, locally installed QEMU, temporary snapshot, restricted networking, loopback forwards and managed process cleanup.
- Explicit local login defaults to verified TLS; plaintext is opt-in on the separate API port. Physical router connections are not automatically changed.
- The genuine VM execution path still needs QEMU and RouterOS integration testing; no automatic image install, VM persistence or multi-VM network orchestration yet.

---

# BloodBox v0.4.0 — Interface preview

- Redesigned Operations interface by default: dedicated session strip, connected-router card, focused/open navigation states, dedicated workspace toolbar, and stronger pane hierarchy.
- Table and log improvements: separate filter/action toolbar, row counts, tinted column headers and alternating row surfaces.
- Router overview: responsive resource cards, framed traffic history and quick access to monitoring/alerts.
- **Settings → Appearance → Interface → Classic** switches back to the previous shell and pane presentation without losing active router sessions, workspace trees or the selected theme. The choice persists across restarts and router tabs.
- Added BloodBox, a near-black/crimson theme inspired by the Blood language site. All existing themes remain available, and theme choice is independent of interface mode.
- Appearance changes are presentation-only; the v0.3.0 API/TLS and configuration limitations still apply.
- Added native scene, appearance persistence, theme contrast and monitor shortcut regression tests.

---

# BloodBox v0.3.0 — Operations preview

- Independent live router tabs (maximum five), background polling, per-session credentials and selection state.
- Up to eight uniquely named, persisted workspaces per router and transport.
- Topology pane with observed neighbors and bridge membership, linked selection, interface traffic monitor and up to 900 in-memory samples.
- Linked inspector follows selected table rows.
- Redacted, bounded configuration snapshots (seven known config tables) and comparison of additions, removals, changed values and firewall/NAT order. Not a full restore image; snapshots are non-atomic and may contain network information and comments.
- Dedicated password-protected router-native backup form; files remain on the router.
- Verified API-SSL by default: OpenSSL 3 memory-BIO transport, CA PEM, SAN verification, TLS 1.2+, no plaintext downgrade. Runtime OpenSSL libraries are not bundled, no revocation/OCSP support; test on CHR or spare hardware first.
- Kept the existing dependency lock, local settings path and internal tilebox module name.
- Native tests and local positive/negative TLS tests added; Windows cross-build is experimental, real-hardware and native GUI smoke testing are still required.

---

# BloodBox 0.2.0 — foundations update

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
