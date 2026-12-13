<?php

/**
 * @file
 * Custom cache implementation for the CTools CSS cache.
 *
 * Backdrop port: cache backends are chosen through settings
 * ("cache_class_<bin>"), which ctools.module registers for the "ctools_css"
 * bin. Only a full cache flush removes the generated CSS files; cron garbage
 * collection leaves them alone.
 */

#[\AllowDynamicProperties]
class CToolsCssCache extends BackdropNullCache {

  /**
   * {@inheritdoc}
   */
  public function flush() {
    ctools_include('css');
    ctools_css_flush_caches();
  }

}
