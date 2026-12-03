SRC_VER = 2.6.12
SRC_NAME = openvpn-$(SRC_VER)
SRC_URL = https://openvpn.org

CFLAGS += -ffunction-sections -fdata-sections
LDFLAGS += -Wl,--gc-sections

all: download_test extract_test config_test
	$(MAKE) -j$(HOST_NCPU) -C $(SRC_NAME)

download_test:
	( if [ ! -f $(SRC_NAME).tar.gz ]; then \
		wget -t5 --timeout=20 --no-check-certificate -O $(SRC_NAME).tar.gz $(SRC_URL); \
	fi )

extract_test:
	( if [ ! -d $(SRC_NAME) ]; then \
		tar zxf $(SRC_NAME).tar.gz; \
	fi )

config_test:
	( if [ -f ./config_done ]; then \
		echo "the same configuration"; \
	else \
		make configure && touch config_done; \
	fi )

configure:
	( cd $(SRC_NAME) ; \
	./configure \
		--prefix=/usr \
		--host=$(HOST_TARGET) \
		--build=$(HOST_BUILD) \
		--disable-debug \
		--disable-plugins \
		--disable-management \
		--disable-pkcs11 \
		--disable-systemd \
		--disable-selinux \
		--disable-unit-tests \
		--enable-small \
		--enable-crypto \
		--enable-ssl \
		--enable-lzo \
		--enable-lz4 \
		--with-crypto-library=openssl \
		OPENSSL_CFLAGS="-I$(STAGEDIR)/include" \
		OPENSSL_LIBS="-L$(STAGEDIR)/lib -lssl -lcrypto" \
		LZO_CFLAGS="-I$(STAGEDIR)/include" \
		LZO_LIBS="-L$(STAGEDIR)/lib -llzo2" \
		LZ4_CFLAGS="-I$(STAGEDIR)/include" \
		LZ4_LIBS="-L$(STAGEDIR)/lib -llz4" \
		IFCONFIG=/sbin/ifconfig \
		ROUTE=/sbin/route \
		NETSTAT=/bin/netstat \
		IPROUTE=/sbin/ip \
	)

clean:
	if [ -f $(SRC_NAME)/Makefile ] ; then \
		$(MAKE) -C $(SRC_NAME) distclean ; \
	fi ; \
	rm -f config_done

romfs:
	$(ROMFSINST) -p +x $(SRC_NAME)/src/openvpn/openvpn /usr/sbin/openvpn
