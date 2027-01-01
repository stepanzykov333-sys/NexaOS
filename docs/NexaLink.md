# NexaLink

**Status:** public protocol overview; implementation is not yet available.

NexaLink is nexaOS's device-to-device communication feature. It lets compatible devices establish trusted, encrypted sessions and exchange messages without requiring an internet connection.

The public NexaLink interface is intended to be available to nexaOS developers. The internal device-discovery implementation is a separate, non-public component named **NexaDiscovery**.

## Public capabilities

- Show compatible nearby devices when discovery is enabled.
- Allow users to explicitly approve pairing.
- Maintain a list of trusted devices.
- Establish encrypted sessions with trusted peers.
- Exchange authenticated messages.
- Revoke trust, forget devices, and terminate active sessions.
- Support protocol-version negotiation and safe failure handling.

## Discovery boundary

NexaDiscovery is responsible for finding compatible devices and supplying candidate records to the public NexaLink service.

The internal discovery design and implementation are intentionally not documented in this public repository. This includes its search strategy, signal/advertisement format, identifiers, timing, filtering, and candidate-selection logic.

The public interface must not expose discovery internals or treat proximity as proof of identity. A discovered candidate is untrusted until pairing has been authenticated and approved by the users.

Conceptual interface:

- `startDiscovery()`: begin discovery and report candidate devices.
- `stopDiscovery()`: stop discovery.
- `onCandidate(candidate)`: report a candidate using only the public fields required by the UI.
- `connect(candidate)`: request a connection to a candidate; this does not grant trust.
  
These names describe the intended API only; they are not implemented symbols.

## Pairing and trust

- Pairing requires explicit confirmation by the users on both devices.
- The UI should display an authentication value derived from the authenticated pairing process so users can compare it on both devices.
- Do not silently treat an unauthenticated or proximity-only connection as a trusted identity.
- Store trusted-peer records and protected key material in device-local storage.
- Provide trusted-device listing, rename, revoke, and forget actions.
- Revocation must terminate active sessions and remove local trust material.

## Secure sessions

NexaLink must use established, reviewed cryptographic implementations rather than custom cryptography.

The implementation is expected to provide:

- Authenticated peer establishment.
- Confidentiality and integrity for application messages.
- Fresh session keys and safe nonce management.
- Replay and sequence-rollback protection.
- Protocol-version and cryptographic-suite validation.
- Downgrade resistance and strict input/length validation.

The concrete cryptographic profile and wire format belong in the implementation's security design and must be reviewed before release. Public API consumers must not depend on private implementation details.

## Public service states

`OFF -> DISCOVERING -> CANDIDATE_FOUND -> PAIRING -> TRUSTED -> CONNECTING -> SECURE_SESSION`

A discovered device is never trusted automatically. Errors, timeouts, authentication failures, cancellation, or revocation must return the service to a safe disconnected state.

## nexaOS integration

The intended public module boundaries are:

- `NexaLinkService`: lifecycle and public session state.
- `NexaLinkDiscoveryProvider`: abstraction implemented by the private NexaDiscovery component.
- `NexaLinkPairing`: user-confirmed pairing and trust changes.
- `NexaLinkSession`: secure-session lifecycle and message API.
- `NexaLinkStore`: device-local trusted-peer storage.
- `NexaLinkMessage`: validated application message interface.

The UI should expose Discovery, Nearby Devices, Pairing Confirmation, Trusted Devices, Messages, and Unpair/Forget actions.

## Implementation status

This document describes intended behavior and API boundaries. It is not a working implementation, a frozen wire-protocol specification, or a security audit.

The NexaDiscovery implementation is not included in this public repository. It will be maintained separately and connected through the public discovery-provider interface.

Before production use, NexaLink requires implementation review, protocol testing, and testing on at least two physical ESP32-S3 devices. Do not use it for sensitive data until that work is complete.
