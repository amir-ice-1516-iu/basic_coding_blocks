# SIM800L AT transactions and MQTT frame basics

Split modem bring-up from application messaging. The C sample sends nothing: it consumes synthetic UART chunks, checks the packet-attach result, then prints a small MQTT PUBLISH frame so you can inspect every byte.

![SIM800L AT transactions and MQTT frame basics flow](lab/flow.svg)

![Animation of AT response, error and deadline](lab/walkthrough.gif)

## Try it

From this folder on Linux or WSL:

```sh
make -C lab demo test examples
```

| Entry | Learn by running |
| --- | --- |
| 1. [demo.c](lab/demo.c) | Combine a simulated packet-attach query with an unsent MQTT frame preview. |
| 2. [02_at_probe_split.c](lab/examples/02_at_probe_split.c) | Exercise the same AT probe response at every byte-split point. |
| 3. [03_at_deadline.c](lab/examples/03_at_deadline.c) | Reject a late completion after a wrap-safe deadline. |
| 4. [04_attach_gate.c](lab/examples/04_attach_gate.c) | Keep `OK`, packet attachment, and broker connectivity as separate states. |
| 5. [05_mqtt_binary_payload.c](lab/examples/05_mqtt_binary_payload.c) | Preserve embedded zero bytes in MQTT payload framing. |

## Reuse it

Copy `lab/block.h` and `lab/block.c` together. Example-specific functions are small enough to extract, but review their assumptions and bring along the matching tests.

This bounded CRLF parser handles two line-mode commands, not a full modem driver. Unknown lines are ignored for transaction completion; real code must route unsolicited notifications, and recover/drain after timeout or protocol error before starting a new transaction. Packet attachment alone does not mean an IP or MQTT session exists. On hardware verify UART levels, supply and operator 2G availability. Use a maintained MQTT client over a transport with verified TLS; the teaching encoder omits CONNECT, keepalive, retries, multi-byte Remaining Length and QoS 1/2. See the [SIMCom SIM800 AT command manual](https://www.simcom.com/technical_files-p4.html?filetype=0&pro_cat=0&pro_li=43&time=0) and [OASIS MQTT 3.1.1, §3.3](https://docs.oasis-open.org/mqtt/mqtt/v3.1.1/os/mqtt-v3.1.1-os.html).

**Exercise:** Add a test that receives `+CGATT: 1` then never receives `OK`. Confirm that the result is timeout and do not advance the bearer state.
