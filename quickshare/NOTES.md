# Quick Share (Nearby Share) RECEIVER in native C++ on Windows

Scope: phone -> PC only, Wi-Fi LAN medium only, no Google account, no BLE.
Sources studied (shallow, blob-filtered clones, nothing executed):
- NearDrop (grishka, Swift, receive+send): `PROTOCOL.md`, `NearbyShare/*.swift`, `NearbyShare/ProtobufSource/*.proto`
- rquickshare (Martichou, Rust): `core_lib/src/hdl/{inbound,mdns,ble,blea}.rs`, `core_lib/src/utils.rs`, README FAQ

Legend: "V" = read directly in the source of both projects (or the one named). UNVERIFIED = not in the source I read
(recollection, inference, or Windows-API behaviour). Neither project was run by me; "works" below means "the project's
inbound path implements exactly this and its README claims it works with Android".

Order of this doc: 1 mDNS, 2 framing, 3 handshake+crypto, 4 sharing layer, 5 protobuf, 6 phone-side conditions,
7 architecture + test plan, 8 risks.

---------------------------------------------------------------------------------------------------------------------
## 1. mDNS advertisement (V)

Service type: `_FC9F5ED42C8A._tcp.local.` (domain empty/.local). The hex = first 6 bytes of
SHA256("NearbySharing") = `fc9f5ed42c8a 5e9e9468...`. Port = any TCP port you listen on (pick fixed, e.g. random once
and persist, so a firewall rule can name it). Advertise A (IPv4) only; rquickshare uses `AddrType::V4` only.

Instance name (the DNS-SD "name" label) = base64url, NO padding, of exactly 10 bytes:

    off len  value
     0   1   0x23         (UNVERIFIED meaning: version=1 in top 3 bits, PCP=3 P2P_POINT_TO_POINT in low 5 bits;
                           both projects hardcode 0x23)
     1   4   endpoint ID = 4 random ASCII alphanumerics [0-9a-zA-Z], chosen once per run
     5   3   service ID hash = FC 9F 5E
     8   2   00 00        (purpose unknown; both projects hardcode zero)

-> 14 chars, e.g. bytes 23 'a' 'b' 'c' 'd' FC 9F 5E 00 00. base64url alphabet `-` `_`, strip `=`.
Full DNS name: `<14chars>._FC9F5ED42C8A._tcp.local`.

TXT record: exactly one key `n`, value = base64url (no padding, ASCII text) of "endpoint info":

    off  len  value
     0    1   flags: bits7-5 version (use 0), bit4 visibility (0 = visible, name present; 1 = hidden),
                      bits3-1 device type (0 unknown, 1 phone, 2 tablet, 3 laptop, 4 car, 5 foldable, 6 XR),
                      bit0 reserved 0.     Laptop/visible/v0 => 0x06.   (V: both projects do `type << 1`)
     1   16   random bytes (salt(2)+encrypted metadata key(14); meaningless without Google certs; random is accepted)
    17    1   N = device name byte length (UTF-8, truncate to 255)
    18    N   device name UTF-8
    18+N  ..  optional TLVs: [type:1][len:1][value]; type 1 = QR-code data, type 2 = vendor id (not needed)

Total must be > 17 bytes. The SAME structure (no base64) arrives in the phone's ConnectionRequest.endpoint_info,
and both projects read name length at byte 17 and device type as `(b0 & 7) >> 1`.

Visibility semantics (V for the bit, rest UNVERIFIED): we have no Google certificate, so we cannot be a "contacts only"
device; a contacts-restricted receiver is one that matches the sender's certificate list via the 16 random bytes.
Our random 16 bytes will never match, so the phone treats us like an unknown device, which Android lists when the
endpoint is visible (bit4=0, name present). Equivalent to "Everyone" from the sender's point of view. Hidden (bit4=1)
is only discoverable by QR flow (needs name decrypt; skip). Android 'Everyone' vs 'Contacts' setting is on the PHONE
for when it RECEIVES; as sender it lists whatever it discovers.

Windows implementation options:
(a) `DnsServiceRegister` / `DNS_SERVICE_INSTANCE` in windns.h (Win10 1809+, no third party). Fill
    pszInstanceName = "<14chars>._FC9F5ED42C8A._tcp.local", pszHostName = "<PCNAME>.local", ip4 = LAN address,
    wPort, keys[]={"n"}, values[]={L"<b64>"}. UNVERIFIED: this API's TXT handling and whether it answers queries
    reliably on ARM64 Windows 11; it is async (callback). Try first, it's the least code.
(b) Fallback: hand-rolled responder over Winsock UDP: join 224.0.0.251:5353 (SO_REUSEADDR; Windows' own DNS client
    also binds 5353, UNVERIFIED that sharing works), answer PTR (`_FC9F5ED42C8A._tcp.local` -> instance), SRV
    (priority 0 weight 0 port host.local), TXT (`\x01n`-style: one string "n=<b64>"), A (host.local -> ip), class
    IN with cache-flush bit on SRV/TXT/A, TTL 120 (75 for host records). Send unsolicited announce x2 at start and
    goodbye (TTL 0) on exit. ~250 lines.
Re-announce: rquickshare re-sends the registration whenever it sees an Android BLE sharing beacon, because Android
"can sometimes not see the mDNS service if it was running BEFORE Android started discovery". Cheap equivalent without
BLE: re-announce every ~10-15 s while visible. UNVERIFIED whether needed.

---------------------------------------------------------------------------------------------------------------------
## 2. TCP framing (V)

Every message in both directions on the TCP socket (plaintext handshake messages AND SecureMessages) is:

    [u32 big-endian length L][L bytes protobuf]

Both implementations cap L at 5 MiB (`SANE_FRAME_LENGTH = 5*1024*1024`); reject larger, close. Receive in two exact
reads (4, then L). No other preamble, no TLS. Plaintext frames: #1 OfflineFrame(ConnectionRequest), #2
Ukey2Message(ClientInit), #3 Ukey2Message(ClientFinish), #4 OfflineFrame(ConnectionResponse) from the phone. After
the phone's ConnectionResponse every frame is a SecureMessage.

State machine for the receiver (identical in both projects):
  Initial --[ConnectionRequest]--> ReceivedConnReq --[ClientInit; send ServerInit]--> SentServerInit
  --[ClientFinish; derive keys]--> ReceivedClientFinish --[ConnectionResponse in; send ConnectionResponse out;
  send PairedKeyEncryption (encrypted)]--> SentConnResponse --[PairedKeyEncryption in; send PairedKeyResult]-->
  SentPairedKeyResult --[PairedKeyResult in]--> ReceivedPairedKeyResult --[Introduction in]--> WaitingForUserConsent
  --[we send Response ACCEPT]--> ReceivingFiles --[all files LAST_CHUNK]--> send Disconnection, close.

---------------------------------------------------------------------------------------------------------------------
## 3. Handshake and crypto

### 3.1 ConnectionRequest (phone -> PC, plaintext OfflineFrame)
OfflineFrame{ version=1, v1{ type=CONNECTION_REQUEST(1), connection_request{...} } }.
Read only `endpoint_info` (field 6, bytes) -> parse as the endpoint-info above (name at byte 17, type `(b0&7)>>1`).
Also present but ignorable: endpoint_id(1), endpoint_name(2, legacy), nonce(4), mediums(5, repeated enum; Wi-Fi LAN=5),
keep_alive_interval_millis(8), keep_alive_timeout_millis(9), medium_metadata(7). No reply is sent to this frame.

### 3.2 UKEY2 (V in both)
ClientInit (phone, `Ukey2Message{message_type=CLIENT_INIT(2), message_data=Ukey2ClientInit}`):
  version == 1; random.len == 32; cipher_commitments[] must contain handshake_cipher=P256_SHA512 (=100) -> keep its
  `commitment` (64 bytes = SHA512 of the raw ClientFinish Ukey2Message bytes); next_protocol == "AES_256_CBC-HMAC_SHA256".
  Keep the RAW bytes of this frame (no length prefix) = `clientInitBytes`.
  On a failed check send Ukey2Message{ALERT, Ukey2Alert{type}} and close. Alert types: BAD_MESSAGE_TYPE=2,
  BAD_MESSAGE_DATA=4, BAD_VERSION=100, BAD_RANDOM=101, BAD_HANDSHAKE_CIPHER=102, BAD_NEXT_PROTOCOL=103.

ServerInit (PC -> phone): generate ephemeral NIST P-256 key pair.
  Ukey2ServerInit{ version=1, random=32 random bytes, handshake_cipher=100, public_key = serialize(GenericPublicKey{
     type=EC_P256(1), ec_p256_public_key{ x, y } }) }
  x and y are SIGNED big-endian two's-complement byte strings (Java BigInteger.toByteArray): strip leading zero bytes
  to minimal length, then prepend 0x00 if the top bit is set. So length is usually 32 or 33, can be shorter.
  (V: NearDrop `asSignedBytes`, rquickshare `to_signed_bytes_be`.) Wrap: Ukey2Message{message_type=SERVER_INIT(3),
  message_data=<ServerInit bytes>}. Raw serialized Ukey2Message bytes = `serverInitBytes`. Send framed (sec. 2).
  Parsing the phone's key: take x,y, if len>32 keep the last 32 bytes, if shorter left-pad zeros to 32.

ClientFinish (phone): Ukey2Message{CLIENT_FINISH(4), message_data=Ukey2ClientFinished{ public_key=serialized
  GenericPublicKey }}. Check `SHA512(rawClientFinishFrameBytes) == commitment` (whole frame, the Ukey2Message
  bytes, not message_data). Mismatch -> abort.

Derivations (all V; both projects identical):
    dhs      = ECDH(serverPriv, clientPub).x            (32-byte big-endian X coordinate)
    S        = SHA256(dhs)
    info     = clientInitBytes || serverInitBytes
    authKey  = HKDF-SHA256(IKM=S, salt=ASCII "UKEY2 v1 auth", info=info, L=32)
    nextSec  = HKDF-SHA256(IKM=S, salt=ASCII "UKEY2 v1 next", info=info, L=32)
    PIN      = see 3.4
    D2Dsalt  = SHA256("D2D") = 82AA55A0D397F88346CA1CEE8D3909B95F13FA7DEB1D4AB38376B8256DA85510
    d2dClient= HKDF(IKM=nextSec, salt=D2Dsalt, info=ASCII "client", L=32)
    d2dServer= HKDF(IKM=nextSec, salt=D2Dsalt, info=ASCII "server", L=32)
    SMsalt   = SHA256("SecureMessage") = BF9D2A53C63616D75DB0A7165B91C1EF73E537F2427405FA23610A4BE657642E
    decryptKey (phone->PC AES) = HKDF(IKM=d2dClient, salt=SMsalt, info="ENC:2", L=32)
    recvHmacKey               = HKDF(IKM=d2dClient, salt=SMsalt, info="SIG:1", L=32)
    encryptKey (PC->phone AES) = HKDF(IKM=d2dServer, salt=SMsalt, info="ENC:2", L=32)
    sendHmacKey               = HKDF(IKM=d2dServer, salt=SMsalt, info="SIG:1", L=32)
HKDF here is standard RFC 5869 with HMAC-SHA256: PRK = HMAC(salt, IKM); L=32 is ONE block so
OKM = HMAC(PRK, info || 0x01). The salt is the HMAC key, IKM the message in the extract step (easy to swap by mistake).
Salts "UKEY2 v1 auth"/"next" are the literal ASCII strings (13 bytes), not hashed (V: both projects).

### 3.3 ConnectionResponse, then PairedKey frames
After ClientFinish the phone sends plaintext OfflineFrame{v1{type=CONNECTION_RESPONSE(2)}}. Then we send plaintext:
    OfflineFrame{version=1, v1{type=CONNECTION_RESPONSE(2), connection_response{ [status=0], response=ACCEPT(1),
                 os_info{type=WINDOWS(3)} }}}
    hex (NearDrop form incl. status=0, OsInfo WINDOWS=3 in THIS enum):
    08 01 12 0C 08 02 1A 08 08 00 18 01 22 02 08 03
(NearDrop sends status=0 + os APPLE(4); rquickshare omits status and sends os LINUX(100). Both work, so OS value is
not checked; WINDOWS=3 here is from the proto. UNVERIFIED that the phone doesn't branch on it.)
Immediately after (encryption now on) send the sharing-layer PairedKeyEncryption (sec 4.1). Plaintext after this point
is a protocol error.

### 3.4 PIN code (shown to user so they can compare with the phone) (V)
    hash=0; mult=1
    for each byte b of authKey (all 32):  s=(int)(int8_t)b;  hash=(hash + s*mult) % 9973;  mult=(mult*31) % 9973
    PIN = printf("%04d", abs(hash))
C++ `%` keeps sign of dividend, which matches Swift/Rust; keep int arithmetic (not unsigned).

### 3.5 SecureMessage wrapping (V)
Wire frame (after framing) = SecureMessage{ header_and_body(1)=HB, signature(2)=HMAC-SHA256(sendHmacKey, HB) (32 bytes) }
HB = serialized HeaderAndBody{ header(1)=Header, body(2)=ciphertext }
Header = { signature_scheme(1)=HMAC_SHA256(1), encryption_scheme(2)=AES_256_CBC(2), iv(5)=16 random bytes,
           public_metadata(6)=GcmMetadata{ type(1)=DEVICE_TO_DEVICE_MESSAGE(13), version(2)=1 } }
Header bytes exactly:  08 01 | 10 02 | 2A 10 <iv16> | 32 04 08 0D 10 01        (28 bytes)
HB = 0A 1C <header 28B> 12 <varint len> <ciphertext>
ciphertext = AES-256-CBC(encryptKey, iv, PKCS7(D2D)), D2D = DeviceToDeviceMessage{ message(1)=serialized OfflineFrame,
             sequence_number(2)=seq } -> bytes `0A <len> <OfflineFrame> 10 <seq>`.
Sequence numbers (V): two independent counters. Our outbound counter starts at 0 and is incremented BEFORE each send
(first encrypted message has seq=1). Inbound: expected = ++clientSeq starting at 1; mismatch -> abort. Counted per
encrypted frame, incl. keep-alives and the empty LAST_CHUNK frames.
Receive: verify HMAC over the raw received header_and_body bytes (constant-time compare, do NOT re-serialize), THEN
decrypt, then parse D2D, check seq, then parse OfflineFrame. (Header.public_metadata/iv: use header.iv from the frame.)
Windows CNG: use BCRYPT_AES_ALGORITHM + BCRYPT_CHAIN_MODE_CBC, set key 32 bytes, BCryptEncrypt/Decrypt with
BCRYPT_BLOCK_PADDING and a COPY of the IV (CNG overwrites the IV buffer).

---------------------------------------------------------------------------------------------------------------------
## 4. Sharing layer (everything rides in encrypted BYTES payloads)

Transport of a sharing `Frame`: serialize it, then send as a PayloadTransfer BYTES payload (V, both projects):
  frame 1: OfflineFrame{ version=1, v1{ type=PAYLOAD_TRANSFER(3), payload_transfer{
             packet_type=DATA(1),
             payload_header{ id=<random int64>, type=BYTES(1), total_size=len, is_sensitive=false },
             payload_chunk{ flags=0, offset=0, body=<serialized sharing Frame> } }}}
  frame 2: same header (same id and total_size), payload_chunk{ flags=1 (LAST_CHUNK), offset=len, body=empty }
Each of the two is encrypted separately => two SecureMessages, two sequence numbers. Android does the same toward us.
A new random id per message. Receiving: reassemble BYTES payload by id: chunk.offset MUST equal bytes buffered so
far; append body; when `flags & 1` the payload is complete -> parse as sharing Frame. Reject total_size > 5 MiB.

### 4.1 PairedKeyEncryption / PairedKeyResult (V; content is dummy, no Google servers)
We send (right after our ConnectionResponse):
  sharing.Frame{ version=1, v1{ type=PAIRED_KEY_ENCRYPTION(3), paired_key_encryption{
      signed_data(1)=72 random bytes, secret_id_hash(2)=6 random bytes }}}
  hex skeleton: 08 01 12 56 08 03 22 52 0A 48 <72B> 12 06 <6B>
When we receive the phone's PairedKeyEncryption we reply:
  Frame{ v1{ type=PAIRED_KEY_RESULT(4), paired_key_result{ status=UNABLE(3) }}}
  hex: 08 01 12 06 08 04 2A 02 08 03
Then we wait for the phone's PairedKeyResult (just advance state, ignore status). Optional field os_type(2) uses the
SHARING OSType enum (IOS=3, WINDOWS=4, MACOS=5; different numbering from OsInfo!), omitted by both projects.
Order caveat (V in NearDrop state machine): PairedKeyEncryption in -> we send PairedKeyResult -> PairedKeyResult in
-> then Introduction. Don't process Introduction earlier.

### 4.2 Introduction (phone -> PC)
Frame{ v1{ type=INTRODUCTION(1), introduction{...} }}. Fields used:
  file_metadata(1) repeated: name(1,string) type(2) payload_id(3,int64) size(4,int64) mime_type(5) id(6) parent_folder(7)
  text_metadata(2) repeated: text_title(2) type(3: TEXT=1, URL=2, ADDRESS=3, PHONE_NUMBER=4) payload_id(4) size(5)
  wifi_credentials_metadata(4): ssid(2) security_type(3) payload_id(4)
Receiver logic (V in both): if file_metadata non-empty and text_metadata empty -> file transfer, remember payload_id ->
{name,size,dest}. If exactly one text_metadata -> text/URL (see 4.5). Else reject with UNSUPPORTED_ATTACHMENT_TYPE(4).
Sanitize `name` for Windows: take basename only, drop `\ / : * ? " < > |` and control chars, strip trailing dots/spaces,
avoid CON/PRN/AUX/NUL/COM1-9/LPT1-9, cap length; on collision append " (1)" before the extension. Pre-check free disk
space; if short reply NOT_ENOUGH_SPACE(3). UNVERIFIED: how Android labels folder shares (parent_folder set).

### 4.3 Accept / reject (PC -> phone)
Frame{ v1{ type=RESPONSE(2), connection_response{ status }}}, Status: ACCEPT=1, REJECT=2, NOT_ENOUGH_SPACE=3,
UNSUPPORTED_ATTACHMENT_TYPE=4, TIMED_OUT=5.
ACCEPT hex: 08 01 12 06 08 02 1A 02 08 01     REJECT: ... 08 02 (last byte 02).
Send ACCEPT only after creating destination files. On reject: send Response, then Disconnection, close (NearDrop does
exactly this). Note the sharing-layer ConnectionResponseFrame (field 3 of sharing V1Frame) is a different message from
the Nearby-Connections ConnectionResponseFrame in 3.3.

### 4.4 File payloads (phone -> PC, after ACCEPT)
OfflineFrame{ v1{ type=PAYLOAD_TRANSFER, payload_transfer{ packet_type=DATA, payload_header{ id=<FileMetadata.payload_id>,
  type=FILE(2), total_size, file_name(5) maybe }, payload_chunk{ flags, offset, body }}}}.
- Look up id in the Introduction map; unknown id -> protocol error.
- chunk.offset MUST equal bytes written so far (V: both enforce). offset+len must be <= declared size.
- Data chunk: flags=0, body non-empty (NearDrop's sender uses 512 KiB chunks; Android's size UNVERIFIED, may be 64 KiB).
- End: a separate chunk with EMPTY body and flags&1 (LAST_CHUNK). Close that file. When the map is empty -> send
  Disconnection and close (V). (rquickshare checks the empty-body branch first, so it never treats flagged chunk with
  data as end; Treat `flags&1` with data as write-then-finish to be safe, UNVERIFIED if Android does it.)
- Multiple files are sequential or interleaved by id; handle by id.
- Other PayloadTransfer packet types (CONTROL(2) with ControlMessage, PAYLOAD_ACK(3)) are not handled by either project
  (rquickshare logs unhandled frame types). Recommended: on CONTROL event PAYLOAD_CANCELED(2) delete that partial file.
  UNVERIFIED.
- Throughput is bounded by AES-CBC+HMAC per frame and per-write syscalls; use one 256 KiB+ read buffer and write
  directly (WriteFile on a pre-opened handle, SetFilePointerEx not needed because offsets are sequential).

### 4.5 Text / URL / clipboard (relevant to "clipboard sharing")
Phone "Share > Quick Share" of selected text or a link: Introduction has one text_metadata (type TEXT or URL,
payload_id, size, text_title = preview). After ACCEPT the content arrives as a BYTES payload with that payload_id,
UTF-8, reassembled as in section 4. NearDrop (URL) opens it; rquickshare strips from the first 0x10 byte (odd
workaround, UNVERIFIED why; safest: use exactly `total_size` bytes, then trim a trailing 0x10 if present).
To set the PC clipboard: OpenClipboard/SetClipboardData(CF_UNICODETEXT) after UTF-8 -> UTF-16. Then send
Disconnection and close. This gives phone->PC clipboard push with no extra code path beyond files. PC->phone is NOT
possible in a receive-only design.

### 4.6 Keep-alive, cancel, disconnect (V)
KEEP_ALIVE: OfflineFrame{ v1{ type=KEEP_ALIVE(5), keep_alive{ ack=true }}} encrypted, hex `08 01 12 06 08 05 32 02 08 01`.
Android sends one every ~10 s (NearDrop doc) and expects traffic back; both projects reply ack to each keep-alive.
Recommended: ALSO send our own keep-alive every 10 s while idle (e.g. while the user decides on the prompt, or
during a long file) so the phone does not time out. UNVERIFIED how long the phone tolerates silence; during a transfer
the phone's own keepalives still get answered so you are mostly covered.
Cancel: sharing Frame type CANCEL(6) (either direction). Receiver: delete partial files, send Disconnection, close.
To cancel ourselves: send Frame{v1{type=CANCEL(6)}} = `08 01 12 02 08 06` then Disconnection.
Disconnection: OfflineFrame{ v1{ type=DISCONNECTION(6), disconnection{} }} encrypted (plaintext only if keys not yet
derived), hex `08 01 12 04 08 06 3A 00`. Then shutdown(SD_SEND) + closesocket. Treat TCP EOF at any time as
cancel; delete files that did not reach LAST_CHUNK.
Other unsolicited frames (BANDWIDTH_UPGRADE_NEGOTIATION=4 etc.): ignore. We never initiate an upgrade so the whole
transfer stays on the TCP socket (this is what NearDrop/rquickshare do; PROTOCOL.md: "It is still not clear how the
actual medium switch occurs").

---------------------------------------------------------------------------------------------------------------------
## 5. Protobuf definitions needed (hand-encode)

Files: NearDrop `NearbyShare/ProtobufSource/` {offline_wire_formats, ukey, securemessage, securegcm(only GcmMetadata/Type),
device_to_device_messages, wire_format, sharing_enums}.proto. rquickshare keeps the same set under `core_lib/src/proto_src/`.
All proto2 (optional presence matters little; just emit what is listed).

Wire basics: tag = (field<<3)|wt; wt 0 varint, 2 length-delimited. int32/int64/bool/enum = varint (negative int64
payload ids = 10-byte varint; read into uint64 then cast). Decoder must skip unknown fields (wt 0,1,2,5) and accept
packed repeated. Emit fields in ascending number order (what protoc does; HMAC is over the bytes you emit, and the
ukey commitment/auth are over the phone's raw bytes, so ordering never matters for interop but be deterministic).

offline_wire_formats.proto  (package location.nearby.connections)
  OfflineFrame:      version(1,enum V1=1)  v1(2,V1Frame)
  V1Frame:           type(1,enum)  connection_request(2)  connection_response(3)  payload_transfer(4)
                     bandwidth_upgrade_negotiation(5)  keep_alive(6)  disconnection(7)
                     enum FrameType: CONNECTION_REQUEST=1 CONNECTION_RESPONSE=2 PAYLOAD_TRANSFER=3
                     BANDWIDTH_UPGRADE_NEGOTIATION=4 KEEP_ALIVE=5 DISCONNECTION=6 PAIRED_KEY_ENCRYPTION=7 ...
  ConnectionRequestFrame (read-only): endpoint_id(1,str) endpoint_name(2,str) handshake_data(3) nonce(4,int32)
                     mediums(5,repeated enum) endpoint_info(6,bytes) medium_metadata(7)
                     keep_alive_interval_millis(8) keep_alive_timeout_millis(9)
  ConnectionResponseFrame: status(1,int32 deprecated) handshake_data(2) response(3,enum ACCEPT=1 REJECT=2)
                     os_info(4,OsInfo) ...   OsInfo{ type(1) ANDROID=1 CHROME_OS=2 WINDOWS=3 APPLE=4 LINUX=100 }
  PayloadTransferFrame: packet_type(1: DATA=1 CONTROL=2 PAYLOAD_ACK=3)  payload_header(2)  payload_chunk(3)  control_message(4)
     PayloadHeader: id(1,int64) type(2: BYTES=1 FILE=2 STREAM=3) total_size(3,int64) is_sensitive(4,bool)
                    file_name(5,str) parent_folder(6,str) last_modified_timestamp_millis(7)
     PayloadChunk:  flags(1,int32; LAST_CHUNK=1) offset(2,int64) body(3,bytes) index(4,int32)
     ControlMessage:event(1: PAYLOAD_ERROR=1 PAYLOAD_CANCELED=2) offset(2)
  KeepAliveFrame: ack(1,bool) seq_num(2,uint32)
  DisconnectionFrame: request_safe_to_disconnect(1,bool) ack_safe_to_disconnect(2,bool)

ukey.proto  (package securegcm)
  Ukey2Message: message_type(1: ALERT=1 CLIENT_INIT=2 SERVER_INIT=3 CLIENT_FINISH=4)  message_data(2,bytes)
  Ukey2Alert: type(1) error_message(2,str)
  Ukey2ClientInit: version(1,int32) random(2,bytes) cipher_commitments(3,repeated{ handshake_cipher(1), commitment(2,bytes) })
                   next_protocol(4,str)
  Ukey2ServerInit: version(1) random(2) handshake_cipher(3: P256_SHA512=100, CURVE25519_SHA512=200) public_key(4,bytes)
  Ukey2ClientFinished: public_key(1,bytes)

securemessage.proto (package securemessage)
  SecureMessage: header_and_body(1,bytes) signature(2,bytes)
  Header: signature_scheme(1: HMAC_SHA256=1) encryption_scheme(2: AES_256_CBC=2) verification_key_id(3) decryption_key_id(4)
          iv(5,bytes) public_metadata(6,bytes) associated_data_length(7)
  HeaderAndBody: header(1,Header) body(2,bytes)
  GenericPublicKey: type(1: EC_P256=1) ec_p256_public_key(2,{ x(1,bytes) y(2,bytes) })
securegcm.proto:  GcmMetadata{ type(1: DEVICE_TO_DEVICE_MESSAGE=13) version(2,int32) }
device_to_device_messages.proto: DeviceToDeviceMessage{ message(1,bytes) sequence_number(2,int32) }

wire_format.proto (package sharing.nearby)
  Frame: version(1: V1=1)  v1(2,V1Frame)
  V1Frame: type(1: INTRODUCTION=1 RESPONSE=2 PAIRED_KEY_ENCRYPTION=3 PAIRED_KEY_RESULT=4 CERTIFICATE_INFO=5 CANCEL=6
           PROGRESS_UPDATE=7)  introduction(2)  connection_response(3)  paired_key_encryption(4)  paired_key_result(5)
  IntroductionFrame: file_metadata(1,rep) text_metadata(2,rep) required_package(3) wifi_credentials_metadata(4,rep)
           app_metadata(5,rep) start_transfer(6,bool) stream_metadata(7,rep) use_case(8: NEARBY_SHARE=1 REMOTE_COPY=2)
  FileMetadata: name(1) type(2) payload_id(3) size(4) mime_type(5) id(6) parent_folder(7) attachment_hash(8) is_sensitive_content(9)
  TextMetadata: text_title(2) type(3) payload_id(4) size(5) id(6) is_sensitive_text(7)       <- note numbering starts at 2
  WifiCredentialsMetadata: ssid(2) security_type(3) payload_id(4) id(5)
  ConnectionResponseFrame (sharing): status(1: ACCEPT=1 REJECT=2 NOT_ENOUGH_SPACE=3 UNSUPPORTED_ATTACHMENT_TYPE=4 TIMED_OUT=5)
           attachment_details(2,map) stream_metadata(3)      (we send only status)
  PairedKeyEncryptionFrame: signed_data(1) secret_id_hash(2) optional_signed_data(3) qr_code_handshake_data(4)
  PairedKeyResultFrame: status(1: UNKNOWN=0 SUCCESS=1 FAIL=2 UNABLE=3)  os_type(2, SHARING OSType: ANDROID=1 CHROME_OS=2 IOS=3 WINDOWS=4 MACOS=5)

Warning: offline_wire_formats.proto also defines a `PairedKeyEncryptionFrame` (signed_data only, field 1 in V1Frame
field 8). Don't confuse; the sharing one (wire_format.proto, V1Frame field 4) is the one used.

Minimal encoder needs: varint, tag+bytes, tag+varint, nested length-delimited. Minimal decoder needs a field iterator
(tag, wt, varint/len slice) and per-message `switch(field)`. ~120 lines total.

---------------------------------------------------------------------------------------------------------------------
## 6. What the phone needs to even try

V (from NearDrop/rquickshare docs): Wi-Fi LAN only. Both devices on the same LAN/subnet, multicast allowed (no AP
client isolation, no guest network, no VPN capturing mDNS). README: "mDNS communication should be allowed on the network".
Phone is the CLIENT: it browses mDNS for `_FC9F5ED42C8A._tcp`, resolves SRV/A, opens TCP to our port, sends
ConnectionRequest. The phone must be on Wi-Fi (not just mobile data) UNVERIFIED but implied by "Wi-Fi LAN".

When does Android scan mDNS (sender side)? V: NearDrop (no BLE possible on macOS) is listed by the phone just from the
mDNS service, so BLE is NOT needed on the PC for the phone to send. UNVERIFIED (inferred): the phone only browses while the
Quick Share sheet is open (scanning "Looking for nearby devices..."). Phone BLE beacon (service UUID 0xFE2C, data
`fc 12 8e 01 42 00 00 00 00 00 00 00 00 00 <10 random>`) is the phone (and rquickshare, to imitate) announcing "I'm sharing/
receiving nearby"; rquickshare listens for it only to re-announce mDNS. We skip BLE entirely. (V that rquickshare Windows
build doesn't use BLE advertiser: `blea` is Linux-only, BleListener is behind feature `experimental`.)

Known failure modes:
1. Phone sheet shows nothing: PC on Public network profile (Windows blocks inbound), TCP port not allowed in firewall,
   mDNS UDP 5353 blocked, VPN/virtual adapters advertise wrong IP, AP isolation, PC on Ethernet VLAN separate from
   Wi-Fi (very common). Check with Wireshark `udp.port==5353` on the PC.
2. Android "didn't see the service because it was already running before discovery started" -> re-announce periodically.
3. Phone lists us then fails at the PIN step: crypto mismatch (see section 8); `adb logcat` is "very verbose" per NearDrop,
   filter e.g. `adb logcat | findstr /i "nearby sharing"` (grep `NearbyConnections`/`NearbySharing` tags UNVERIFIED).
4. Device appears with wrong icon/no name: endpoint info < 18 bytes, bad length byte, or visibility bit set.
5. Transfer starts then dies at ~10-30 s of idle: missing keep-alive replies.
6. Files cut short: not honouring empty LAST_CHUNK, or sequence number drift after a dropped frame.
7. "Samsung did something shady with Quick Share" (rquickshare README): Samsung phones may not list receivers; user's
   OnePlus 13R with Google Quick Share is the intended path (Google Play services implementation = what NearDrop targets).
8. Google may change protocol server-side/GMS updates; UNVERIFIED current as of 2026 for the 13R's GMS build. Both repos'
   code is old (2023-2025); newer GMS might add required fields or prefer other mediums (see risk 3).

---------------------------------------------------------------------------------------------------------------------
## 7. Recommended minimal C++ architecture and test plan

Files (single exe or one module, no deps beyond Win32): 
- `pb.h`            varint/tag encoder + field-iterator decoder (section 5)
- `crypto.h/.cpp`   BCrypt wrappers: Rng, Sha256, Sha512, HmacSha256, Hkdf32, AesCbcEnc/Dec(PKCS7), EcdhP256 (gen key, export
                    X/Y BE, import peer X/Y, raw shared X)
- `ukey2.cpp`       ClientInit parse, ServerInit build, ClientFinish verify, key schedule (section 3), PIN
- `session.cpp`     one connection thread: read frame loop, state machine (section 2), SecureMessage seal/open, payload
                    reassembly, file writer, keep-alive timer (use a send mutex; keep-alive from a timer thread)
- `mdns.cpp`        DnsServiceRegister or UDP responder (section 1)
- `main.cpp`        Winsock listener (AF_INET, bind port, backlog 4; accept -> new thread), UI hook: callback
                    `bool onIntroduction(deviceName, pin, files[]/text)` returning accept/reject, `onProgress`, `onDone`.
Decisions: blocking sockets + one thread per connection (only one at a time needed; reject a 2nd while one active);
fixed 5 MiB frame cap; read timeout 30 s on sockets (SO_RCVTIMEO) except while waiting for user consent (use keep-alive);
all state per connection; wipe keys on close; never write outside the chosen download dir (sanitize names).
Integration with a UI is a callback so the consent prompt can be a toast/small window in the host app.

Crypto mapping (CNG): BCryptOpenAlgorithmProvider with BCRYPT_ECDH_P256_ALGORITHM, BCryptGenerateKeyPair(256),
BCryptFinalizeKeyPair, BCryptExportKey(BCRYPT_ECCPUBLIC_BLOB) -> header{ULONG magic=BCRYPT_ECDH_PUBLIC_P256_MAGIC,
ULONG cbKey=32} || X(32) || Y(32) big-endian. Import peer with the same blob. BCryptSecretAgreement then
BCryptDeriveKey(..., BCRYPT_KDF_RAW_SECRET, ...). UNVERIFIED from the sources but documented CNG behaviour: the raw
secret comes out LITTLE-ENDIAN, so REVERSE the 32 bytes before SHA256 (this is the most likely first-run failure).
Validate the peer point is on the curve (import does) and reject otherwise.
HMAC: BCryptOpenAlgorithmProvider(BCRYPT_SHA256_ALGORITHM, BCRYPT_ALG_HANDLE_HMAC_FLAG) + BCryptCreateHash with the key.
SHA-512: BCRYPT_SHA512_ALGORITHM. RNG: BCryptGenRandom(NULL, buf, n, BCRYPT_USE_SYSTEM_PREFERRED_RNG).
Hand HKDF (3 lines on top of HMAC) rather than BCRYPT_HKDF_ALGORITHM.

Test plan
 T0 offline unit tests (no phone): protobuf encode/decode round-trips against the hex in sections 3.3/4.1/4.3/4.6;
    SecureMessage seal->open self-loop; HKDF against RFC 5869 test case 1 (SHA-256); PIN function on a fixed key;
    ECDH both directions equal after the byte-order fix; a built-in test UKEY2 CLIENT (reverse the roles: compute client key
    schedule) proves your server side is self-consistent. This cannot prove interop, only catch bugs.
 T1 mDNS only: run with the TCP listener; from the phone/another PC confirm the instance appears. On Windows use
    Wireshark (`udp.port==5353`), or Bonjour `dns-sd -B _FC9F5ED42C8A._tcp`. Confirm A record is the LAN IPv4 and port matches.
    Set network profile Private; add inbound firewall rules for the TCP port and UDP 5353.
 T2 OnePlus 13R: Wi-Fi same SSID, Quick Share open from Share sheet of any photo, wait ~10-20 s. Expect the PC name with
    a laptop icon. If absent: T1 checks, then wait/re-announce, then try phone's Files > Nearby Share tab (README workaround).
 T3 tap the PC: log every frame in hex. Success checkpoints (log lines): got ConnectionRequest(name), got ClientInit, sent
    ServerInit, got ClientFinish + commitment OK, PIN shown. The PIN on PC MUST equal the PIN on the phone: this
    validates ECDH byte order, signed-int encoding, HKDF salts and info. If wrong, the phone usually aborts right here.
 T4 key schedule validity: got phone ConnectionResponse, we reply; first encrypted frame from phone must pass HMAC and
    have seq 1 and parse (the phone's PairedKeyEncryption). HMAC fails => key assignment swapped (decrypt uses CLIENT keys).
 T5 Introduction with 1 small image -> prompt -> ACCEPT -> file arrives, size and SHA256 match original. Then multi-file,
    a 1 GB file (watch throughput and keep-alives), cancel on phone mid-transfer (partial deleted), reject on PC, text
    share (clipboard), URL share, share with the PC prompt left for >30 s (keep-alive), kill TCP mid-transfer.
 T6 Lock-screen/phone-sleep and PC sleep/resume (re-announce mDNS on resume; WM_POWERBROADCAST).
 Throughput expectation UNVERIFIED: with AES-NI CNG and 256 KiB reads, local Wi-Fi 5/6 speeds (>=50 MB/s) are
 limited by Wi-Fi, not CPU, on ARM64 too (ARM crypto extensions); the phone may still prefer Wi-Fi Direct/hotspot upgrade
 on its own (we never offer it).

---------------------------------------------------------------------------------------------------------------------
## 8. Risks (ranked)

1. Discovery on Windows. The phone only talks to us if our mDNS record is seen. DnsServiceRegister behaviour/TXT support,
   port 5353 sharing with the Windows DNS client, Public network profile, Wi-Fi vs Ethernet segmentation, and VPN/vEthernet
   adapters picking the wrong IP are all UNVERIFIED and are the most likely reasons for "nothing shows up". Mitigation: T1
   with Wireshark first, fixed port + firewall rules, IPv4-only on the LAN adapter, periodic re-announce.
2. Crypto byte-level mismatches that look identical to "phone silently aborts": (a) CNG RAW_SECRET little-endian,
   (b) signed big-endian x/y encoding (leading 0x00 / shorter than 32), (c) UKEY2 salts are literal ASCII not hashes,
   but D2D/SecureMessage salts are SHA256 hex constants, (d) decrypt uses the CLIENT keys / send uses the SERVER keys,
   (e) sequence numbers count every encrypted frame, (f) HMAC over the received raw bytes. The 4-digit PIN compare (T3)
   is the single best oracle.
3. Protocol drift on the phone side. NearDrop/rquickshare are the only references and I did not run them; the OnePlus 13R's
   current Google Play services Quick Share may behave differently (extra required fields in introduction/payload
   control frames, different mediums preference, keep-alive timeouts, or refusing non-registered/unknown-visibility
   devices). All 'V' claims hold for the older GMS the projects were tested against. Mitigation: log every frame hex and
   `adb logcat`, keep the decoder tolerant (skip unknown fields), and be ready for a first-run failure investigation.

Other risks: no Google account => phone shows an 'unknown device' (some builds may hide or warn); file name path
traversal if the Introduction name is not sanitized; DoS from a hostile LAN peer (we accept any connection and prompt)
=> rate-limit, require consent before writing anything, single-connection only; user consent UI is the only
authentication besides the PIN compare, so show the PIN in the prompt.
