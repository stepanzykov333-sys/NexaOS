# NexaLink Protocol

**Status:** design draft; not implemented or hardware-validated.

NexaLink is the nearby-device discovery, pairing, and encrypted messaging service for nexaOS. Discovery is automatic; application data is exchanged only after explicit pairing and trust establishment.

## Goals

- Discover compatible nexaOS devices nearby without an internet connection.
- Require user-approved pairing before exchanging application messages.
- Authenticate peers and protect message confidentiality and integrity.
- Support revocation (unpairing), replay protection, and protocol-version negotiation.
- Keep the transport behind an interface so BLE can be the first implementation and other radios can be added later.

## Non-goals

- No claim that RSSI provides reliable physical distance measurement.
- No unauthenticated message exchange or automatic trust based only on proximity.
- No custom cryptographic algorithms. Use established, reviewed primitives and platform implementations.
- No transmission of secret keys in discovery advertisements.

## MVP transport

Use Bluetooth Low Energy (BLE) for discovery and the initial connection on ESP32-S3.

1. Advertise a compact NexaLink service identifier, protocol major version, and a rotating/non-stable discovery token.
2. Scan for compatible advertisements and display nearby candidates with approximate signal strength.
3. Connect through a BLE GATT service and begin authenticated pairing.
4. After pairing, establish an encrypted application session and exchange messages.
5. Disconnect cleanly and retain only the material needed for trusted reconnection.

BLE advertisements are public and observable. They must not contain message contents, long-term secret keys, or a permanent device identifier. RSSI is only a rough signal indicator, not proof of distance.

## Pairing and trust model

Pairing must be explicitly approved by the user on both devices. The UI should show a short authentication string or numeric comparison derived from the authenticated key exchange; users compare the same value on both screens and confirm it. A passkey/numeric-comparison method supported by the BLE stack may be used, but the application must not silently accept Just Works pairing as authenticated identity proof.

After successful pairing:

- Store the peer identity, negotiated protocol version, and protected key material in NVS.
- Mark the peer as trusted only after both sides confirm pairing.
- Provide a trusted-device list with rename, revoke, and forget actions.
- On unpair, delete local trust material and terminate active sessions.
- Re-pairing is required after trust is revoked or identity verification fails.

## Cryptographic profile (proposed)

Use a versioned, fixed allow-list of standard algorithms:

- Key agreement: X25519.
- Key derivation: HKDF-SHA-256.
- Authenticated encryption: ChaCha20-Poly1305 (or AES-CCM if required by the selected BLE/security stack and reviewed as a separate suite).
- Randomness: the ESP32 hardware-backed cryptographic random source via the supported platform API.

The handshake must authenticate the exchanged ephemeral public keys using the paired identity/trust process. Derive independent directional session keys and nonce material. Never reuse a nonce with the same AEAD key. Include protocol version, suite, session identifier, message type, and sequence number as authenticated associated data where appropriate.

Do not allow the peer to choose arbitrary algorithms from an advertisement or message. Negotiate only locally supported suites, bind the selected suite into the authenticated transcript, and reject downgrade attempts. Use a reviewed cryptographic library; do not implement primitives manually.

## Message framing (logical format)

The wire format is not frozen yet. A future binary frame should include:

| Field | Purpose |
| --- | --- |
| Version | Protocol major/minor version |
| Type | Handshake, data, acknowledgement, or control |
| Suite | Selected allow-listed cryptographic suite |
| Session ID | Distinguishes active sessions |
| Sequence | Monotonic per-direction counter |
| Ciphertext length | Bounds-checking before allocation |
| Ciphertext | Encrypted application payload |
| Authentication tag | AEAD integrity/authentication |

Nonce construction and field sizes must be specified before implementation. Reject malformed lengths, unknown critical fields, sequence rollback, duplicate/replayed frames, and unsupported versions.

## Service states

`OFF -> DISCOVERING -> CANDIDATE_FOUND -> PAIRING -> TRUSTED -> CONNECTING -> SECURE_SESSION`

Failure, timeout, user cancellation, authentication mismatch, or revocation must return the service to a safe disconnected state. A discovered device is never treated as trusted.

## nexaOS integration

Suggested module boundaries:

- `NexaLinkService`: lifecycle, discovery and session state machine.
- `NexaLinkTransport`: transport interface; first backend is BLE GATT.
- `NexaLinkPairing`: user-confirmed peer authentication and trust changes.
- `NexaLinkCrypto`: wrappers around reviewed platform crypto primitives.
- `NexaLinkStore`: versioned NVS storage for trusted peer records.
- `NexaLinkMessage`: bounded framing, validation, replay checks and dispatch.

The UI should expose Discovery, Nearby Devices, Pairing Confirmation, Trusted Devices, Messages, and Unpair/Forget actions.

## Initial implementation milestones

1. Define service UUIDs, advertisement fields, and a bounded GATT protocol.
2. Implement discovery only; show candidates and RSSI without trusting them.
3. Implement two-sided authenticated pairing and user confirmation.
4. Persist and revoke trust records safely in NVS.
5. Add session key derivation, AEAD framing, counters, and replay tests.
6. Add message UI and reconnect behavior.
7. Test on two physical ESP32-S3 devices, including malformed packets, interrupted pairing, key mismatch, replay, and power loss.

**Security note:** this document is a design proposal, not a security audit. Do not use NexaLink for sensitive data until the implementation has been reviewed and tested.
