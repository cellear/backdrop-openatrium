# Open Atrium acceptance features

Written against Drupal 7 Open Atrium 7.x-2.652 (see DOC/acceptance-features.md).

    d7-baseline/build.sh        # once
    d7-baseline/run-behat.sh    # all features, inside the baseline container
    d7-baseline/run-behat.sh features/events.feature

`features/scratch/` is git-ignored: put throwaway exploration features there.
`files/` holds files the features upload or attach.
