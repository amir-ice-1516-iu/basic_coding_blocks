# 33 · GPRS / MQTT: modem connection lifecycle

![A simulated device attaches to GPRS, attempts MQTT, then reconnects with backoff](lab/flow.svg)

Flow: Attach GPRS | Connect MQTT | Report ready | Back off on failure

![Animated walkthrough of modem link lifecycle](lab/walkthrough.gif)

A cellular link can fail at more than one layer. Model the phases independently
so a late modem response cannot accidentally bring a newer connection online.

```sh
python lab/block.py
python -m unittest discover -s lab -v
```

Expect `attach_gprs`, `connect_mqtt`, `link_ready`, then `close_link` with
retry at 1,400 ms. Copy `lab/block.py` for an **offline-tested state machine**.
Call `tick(now_ms)` regularly and send adapter events with the current attempt ID.
Use a monotonic time base and a single owner; returned actions must be serviced by
your adapter. A link-ready action does not prove a publish was acknowledged.

**Try it:** deliver the previous attempt's success after a timeout; confirm that
the new attempt is unchanged. Test actual modem commands, SIM provisioning,
antenna, supply peaks and local 2G service availability separately. This lab does
not talk to hardware, enable plaintext MQTT, or embed credentials. For deployment
use an approved module and maintained MQTT/TLS stack with certificate validation,
publish acknowledgment, a durable bounded outbox if loss matters, and retry jitter
for fleets. Verify those against your target module and broker.
