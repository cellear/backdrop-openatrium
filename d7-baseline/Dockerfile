# PHP 7.3.33 + Apache + all extensions D7 Open Atrium needs (gd, pdo_mysql,
# imagick, zip, ...). Lando's image: Debian packages can't be installed from
# the cloud containers, and Luke's local OA site runs PHP 7.3 too.
FROM devwithlando/php:7.3-apache-4

# Optional extra CA (an egress proxy that re-terminates TLS).
COPY .proxy-ca.crt /usr/local/share/ca-certificates/proxy-ca.crt
RUN update-ca-certificates

RUN { echo 'memory_limit=1024M'; echo 'max_execution_time=600'; echo 'upload_max_filesize=32M'; \
      echo 'post_max_size=32M'; echo 'sendmail_path=/bin/true'; echo 'date.timezone=UTC'; } \
      > /usr/local/etc/php/conf.d/90-openatrium.ini

# Drush 8.5.0, as Luke's local site. Installed with Composer, not as a phar:
# D7's phar stream wrapper guard breaks drush.phar at shutdown (drush scr etc).
RUN COMPOSER_ALLOW_SUPERUSER=1 COMPOSER_HOME=/opt/composer composer global require drush/drush:8.5.0 --no-interaction \
 && ln -sf /opt/composer/vendor/bin/drush /usr/local/bin/drush

COPY apache-site.conf /etc/apache2/sites-available/000-default.conf
RUN echo "Listen 8080" > /etc/apache2/ports.conf && a2enmod rewrite
WORKDIR /var/www/drupal
