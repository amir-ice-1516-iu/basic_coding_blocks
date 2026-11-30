# What to add next

Prioritize modules that solve a real integration problem and are independently
testable. A block is ready to reuse when it has a small API, an example,
failure tests, clear limits, and known licence/provenance.

1. **UART/AT transaction layer.** Build on the line framer. Test partial
   input, unsolicited lines during a command, terminal responses, disconnect,
   and timeouts using fictional traces and a fake clock.
2. **SQLite telemetry outbox.** Show durable enqueue, stable message IDs,
   explicit acknowledgment, retention limits, and restart recovery. Simulate
   disk-full handling and duplicate delivery without a live broker.
3. **Industrial read-only gateway example.** Poll a simulated Modbus meter,
   normalize units and timestamps, and buffer readings offline. Add stale
   sensor detection and test reconnect behavior before trying real hardware.
4. **Portable CLI and structured logging.** Add a small parameterized CLI,
   built-in help, stable exit codes, timestamped logs, and a test proving
   secrets are not logged.
5. **Release hygiene.** Add supported Python/OS test jobs and a clean release
   process for the curated modules. Review legacy material separately for
   credentials, distribution rights, and generated artifacts. Any removals,
   migrations, or history changes should have their own review.

Do not add an external service or dependency just to demonstrate a pattern.
When one is necessary, document installation, configuration, and test it
without using production accounts.
