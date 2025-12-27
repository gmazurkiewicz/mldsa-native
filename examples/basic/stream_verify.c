/*
 * Example: Streaming signature verification
 *
 * Demonstrates creating a keypair, signing a message, and verifying the
 * signature by feeding the message in multiple fragments to the streaming
 * verification API.
 */

#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include <mldsa_native.h>
#include "test_only_rng/notrandombytes.h"
#include "stream_verify.h"

#define CHECK(x)                                              \
  do                                                          \
  {                                                           \
    int rc;                                                   \
    rc = (x);                                                 \
    if (!rc)                                                  \
    {                                                         \
      fprintf(stderr, "ERROR (%s,%d)\n", __FILE__, __LINE__); \
      return 1;                                               \
    }                                                         \
  } while (0)

static const char TEST_MSG[] = "Streaming test message for ML-DSA";
static const size_t TEST_MSG_LEN = sizeof(TEST_MSG) - 1;
static const char TEST_CTX[] = "stream_ctx";
static const size_t TEST_CTX_LEN = sizeof(TEST_CTX) - 1;

int stream_verify_main(void)
{
  uint8_t pk[CRYPTO_PUBLICKEYBYTES];
  uint8_t sk[CRYPTO_SECRETKEYBYTES];
  uint8_t sig[CRYPTO_BYTES];
  size_t siglen;

  /* Test-only RNG */
  randombytes_reset();

  printf("ML-DSA streaming verify example (level %d)\n", MLD_CONFIG_PARAMETER_SET);

  CHECK(crypto_sign_keypair(pk, sk) == 0);
  CHECK(crypto_sign_signature(sig, &siglen, (const uint8_t *)TEST_MSG, TEST_MSG_LEN,
                              (const uint8_t *)TEST_CTX, TEST_CTX_LEN, sk) == 0);

  /* Split the message into two fragments and feed via streaming API */
  size_t split = TEST_MSG_LEN / 2;

  /* Allocate an opaque byte buffer for the streaming state. */
  size_t st_size = crypto_sign_verify_stream_state_size();
  unsigned char stbuf[st_size];

  CHECK(crypto_sign_verify_stream_init_buf(stbuf, pk, (const uint8_t *)TEST_CTX, TEST_CTX_LEN) == 0);
  CHECK(crypto_sign_verify_stream_update_buf(stbuf, (const uint8_t *)TEST_MSG, split) == 0);
  CHECK(crypto_sign_verify_stream_update_buf(stbuf, (const uint8_t *)TEST_MSG + split, TEST_MSG_LEN - split) == 0);
  CHECK(crypto_sign_verify_stream_final_buf(stbuf, sig, siglen, pk) == 0);
  crypto_sign_verify_stream_release_buf(stbuf);

  printf("Streaming verification succeeded\n");
  return 0;
}
