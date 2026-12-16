# System overview

## Baseline target

The ESP32-S3 is the sole required processor and hardware authority. No Raspberry Pi, secondary display, or external AI service is needed for local room control. Cloud is an optional runtime capability of the baseline firmware, used only for explicitly invoked general questions.

```text
BME280 -> I2C -> environment service -> selected display information
INMP441 -> I2S -> audio acquisition -> local ESP-SR recognition
                                              |
Manual knob -> manual interface ------------- command routing
                                              |
                       system policy / subsystem service actions
                             |          |             |
                          lighting     timer       display view
                             |
                        WS2812E driver

Explicit cloud question + permissions -> audio capture / network API
                                     -> text answer -> same display view
```

This diagram represents logical responsibilities, not approved filenames, queues or function signatures. Current source is much earlier in development; see [status](../development/current-status.md).

## Control and state

The system manager coordinates lifecycle and shared system policy; individual services own their subsystem state. A command router dispatches recognized user actions to appropriate services. Manual and local voice entry should reach the same approved behavior rather than maintain unrelated copies. Environment, countdown and lighting remain independent of display view.

Timer expiry changes the persistent lighting base state; transient acknowledgements restore it afterward. A manual or voice default-light action dismisses the reminder. Cloud response occupies the single display region until explicit return to default; other background operations continue. No automatic return or animations.

## Privacy and cloud path

Wake word -> local recognition -> either local action or explicit cloud invocation. When microphone and cloud permission allow it, acquire the question and use the selected remote speech/question API; render returned text. Ordinary local commands remain offline. Microphone enable is manual only; disable is manual or voice. Cloud gating is independent. Failures and cancellation semantics must be defined before integration; no provider or transport implementation selected yet.

## Architecture boundaries

See [component responsibilities](component-responsibilities.md), [RTOS architecture](rtos-architecture.md), [interfaces](../interfaces/INDEX.md) and [hardware](../hardware/INDEX.md). Inactive possibilities are separately recorded in [stretch goals](../stretch-goals/INDEX.md); they do not impose baseline dependencies or interfaces.
