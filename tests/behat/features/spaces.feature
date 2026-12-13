@api
Feature: Create and view spaces
  In order to give a team its own collaboration area
  As a site administrator
  I need to create spaces

  Background:
    Given users:
      | name      | mail                  | roles         |
      | oa_admin  | oa_admin@example.com  | administrator |
      | oa_member | oa_member@example.com |               |

  Scenario: An administrator creates a public space and becomes its manager
    Given I am logged in as "oa_admin"
    When I visit "node/add/oa-space"
    And I fill in "Title" with "Acme Project"
    And I select the radio button "Public - accessible to all site users"
    And I press "Publish"
    Then I should see "Space Acme Project has been created."
    And I should see "You are the group manager"
    And "oa_admin" should be a member of the space "Acme Project"

  Scenario: An administrator creates a private space
    Given I am logged in as "oa_admin"
    When I visit "node/add/oa-space"
    And I fill in "Title" with "Secret Project"
    And I select the radio button "Private - accessible only to space members"
    And I press "Publish"
    Then I should see "Space Secret Project has been created."
    And I should see "This page is Private"

  Scenario: A subspace inherits from its parent space
    Given spaces:
      | title      | visibility | parent     |
      | Agency     | public     |            |
      | Division A | public     | Agency     |
    And I am logged in as "oa_admin"
    When I visit the node "Agency"
    Then I should see "Division A"
