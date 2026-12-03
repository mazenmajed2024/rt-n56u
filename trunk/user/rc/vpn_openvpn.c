python3 -c '
with open("user/rc/openvpn.c", "r") as f:
    code = f.read()

target = "int start_openvpn_client(void)\n{"
patch = """int start_openvpn_client(void)
{
	if (f_exists("/etc/storage/openvpn/client/custom.ovpn")) {
		FILE *fp_ovpn;
		mkdir_if_none(OVPN_DIR, 0755);
		doSystem("cp -f /etc/storage/openvpn/client/custom.ovpn %s", OVPN_CLIENT_CONF);
		fp_ovpn = fopen(OVPN_CLIENT_CONF, "a");
		if (fp_ovpn) {
			fprintf(fp_ovpn, "\\n# Auto-compatibility for modern & legacy .ovpn\\n");
			fprintf(fp_ovpn, "data-ciphers AES-256-GCM:AES-128-GCM:CHACHA20-POLY1305:AES-256-CBC:AES-128-CBC\\n");
			fprintf(fp_ovpn, "data-ciphers-fallback AES-256-CBC\\n");
			fprintf(fp_ovpn, "tls-version-min 1.0\\n");
			fclose(fp_ovpn);
		}
		chmod(OVPN_CLIENT_CONF, 0600);
		return eval("/usr/sbin/openvpn", "--daemon", "openvpn-cli", "--cd", OVPN_DIR, "--config", OVPN_CLIENT_CONF);
	}"""

if target in code and "custom.ovpn" not in code:
    code = code.replace(target, patch, 1)
    with open("user/rc/openvpn.c", "w") as f:
        f.write(code)
    print("SUCCESS: openvpn.c patched!")
else:
    print("INFO: Already patched or target signature differs.")
'
