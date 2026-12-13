<?php

/**
 * @file
 * Extends MediaVimeoStreamWrapper to use the local fake oEmbed endpoint.
 */

/**
 * A test stream wrapper for Vimeo videos.
 */
class MediaVimeoTestStreamWrapper extends MediaVimeoStreamWrapper {

  function getOriginalThumbnailPath() {
    $parts = $this->get_parameters();
    $uri = file_stream_wrapper_uri_normalize('vimeo://v/' . check_plain($parts['v']));
    $response = backdrop_http_request(media_vimeo_test_oembed_url($uri));

    if (!isset($response->error)) {
      $data = backdrop_json_decode($response->data);
      return $data['thumbnail_url'];
    }
    throw new Exception(t('Error Processing Request. (Error: %code, %error)', array('%code' => $response->code, '%error' => $response->error)));
  }

}
