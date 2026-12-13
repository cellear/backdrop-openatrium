@api @mail
Feature: Email notifications
  In order to hear about new work
  As a space member
  I need to be emailed when content is posted in my space

  Background:
    Given users:
      | name        | mail                    |
      | oa_poster   | oa_poster@example.com   |
      | oa_follower | oa_follower@example.com |
      | oa_stranger | oa_stranger@example.com |
    And spaces:
      | title       | visibility |
      | Notify Club | private    |
    And the space "Notify Club" notifies its members
    And "oa_poster" is a member of the space "Notify Club"
    And "oa_follower" is a member of the space "Notify Club"

  Scenario: Space members are emailed about a new discussion
    Given I am logged in as "oa_poster"
    When I visit the node "Notify Club"
    And I visit "node/add/oa-discussion-post"
    And I fill in "Title" with "Big news"
    And I fill in "Body" with "We shipped it."
    And I press "Publish"
    Then I should see "Notifications sent to"
    And an email should have been sent to "oa_follower" with "Big news" in the subject
    And no email should have been sent to "oa_stranger"

  Scenario: Notifications can be skipped for a post
    Given I am logged in as "oa_poster"
    When I visit the node "Notify Club"
    And I visit "node/add/oa-discussion-post"
    And I fill in "Title" with "Quiet note"
    And I fill in "Body" with "Nobody needs to know."
    And I check the box "Do not send notifications for this update."
    And I press "Publish"
    Then I should not see "Notifications sent to"
    And no email should have been sent to "oa_follower"
