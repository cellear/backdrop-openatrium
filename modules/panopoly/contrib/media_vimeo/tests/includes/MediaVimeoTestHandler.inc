<?php

/**
 * @file
 * Extends MediaInternetVimeoHandler to use the local fake oEmbed endpoint.
 */

/**
 * A test handler for Vimeo videos.
 */
class MediaVimeoTestHandler extends MediaInternetVimeoHandler {

  public function getOEmbed() {
    $uri = $this->parse($this->embedCode);
    $response = backdrop_http_request(media_vimeo_test_oembed_url($uri));

    if (!isset($response->error)) {
      return backdrop_json_decode($response->data);
    }
    throw new Exception("Error Processing Request. (Error: {$response->code}, {$response->error})");
  }

  static public function validId($id) {
    $uri = file_stream_wrapper_uri_normalize('vimeo://v/' . check_plain($id));
    $response = backdrop_http_request(media_vimeo_test_oembed_url($uri), array('method' => 'HEAD'));

    if ($response->code == 401) {
      throw new MediaInternetValidationException('Embedding has been disabled for this Vimeo video.');
    }
    elseif ($response->code != 200) {
      throw new MediaInternetValidationException('The Vimeo video ID is invalid or the video was deleted.');
    }

    return TRUE;
  }

}
